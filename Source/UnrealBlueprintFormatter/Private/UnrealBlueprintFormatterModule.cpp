#include "Modules/ModuleManager.h"

#include "BlueprintEditor.h"
#include "BlueprintEditorModule.h"
#include "BlueprintGraphFormatService.h"
#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "Framework/Commands/Commands.h"
#include "Framework/Commands/UICommandList.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "GraphEditor.h"
#include "Styling/AppStyle.h"
#include "ToolMenus.h"

#define LOCTEXT_NAMESPACE "FUnrealBlueprintFormatterModule"

class FUnrealBlueprintFormatterCommands final : public TCommands<FUnrealBlueprintFormatterCommands>
{
public:
	FUnrealBlueprintFormatterCommands()
		: TCommands<FUnrealBlueprintFormatterCommands>(
			TEXT("UnrealBlueprintFormatter"),
			LOCTEXT("CommandContextDesc", "Unreal Blueprint Formatter"),
			NAME_None,
			FAppStyle::GetAppStyleSetName())
	{
	}

	virtual void RegisterCommands() override
	{
		UI_COMMAND(
			FormatAll,
			"Format All",
			"Format all nodes in the current graph.",
			EUserInterfaceActionType::Button,
			FInputChord());
		UI_COMMAND(
			FormatSelected,
			"Format Selected",
			"Format selected nodes in the current graph.",
			EUserInterfaceActionType::Button,
			FInputChord());
	}

	TSharedPtr<FUICommandInfo> FormatAll;
	TSharedPtr<FUICommandInfo> FormatSelected;
};

class FUnrealBlueprintFormatterModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		if (!IsRunningCommandlet())
		{
			FUnrealBlueprintFormatterCommands::Register();

			FBlueprintEditorModule& BlueprintEditorModule =
				FModuleManager::LoadModuleChecked<FBlueprintEditorModule>("Kismet");

			BlueprintEditorToolbarExtender =
				FBlueprintEditorModule::FBlueprintEditorToolbarExtender::CreateRaw(
					this,
					&FUnrealBlueprintFormatterModule::OnExtendBlueprintEditorToolbar);

			BlueprintEditorModule.GetAllBlueprintEditorToolbarExtenders().Add(BlueprintEditorToolbarExtender);
		}
	}

	virtual void ShutdownModule() override
	{
		if (FModuleManager::Get().IsModuleLoaded("Kismet"))
		{
			FBlueprintEditorModule& BlueprintEditorModule =
				FModuleManager::GetModuleChecked<FBlueprintEditorModule>("Kismet");
			BlueprintEditorModule.GetAllBlueprintEditorToolbarExtenders().RemoveAll(
				[this](const FBlueprintEditorModule::FBlueprintEditorToolbarExtender& Extender)
				{
					return Extender.GetHandle() == BlueprintEditorToolbarExtender.GetHandle();
				});
		}

		if (!IsRunningCommandlet())
		{
			FUnrealBlueprintFormatterCommands::Unregister();
		}
	}

private:
	TSharedRef<FExtender> OnExtendBlueprintEditorToolbar(
		const TSharedRef<FUICommandList> InCommandList,
		const TArray<UBlueprint*>& InBlueprints,
		TSharedRef<FBlueprintEditor> InBlueprintEditor)
	{
		const TSharedRef<FUICommandList> FormatterCommandList = MakeShared<FUICommandList>();
		const TWeakPtr<FBlueprintEditor> WeakBlueprintEditor = InBlueprintEditor;

		FormatterCommandList->MapAction(
			FUnrealBlueprintFormatterCommands::Get().FormatAll,
			FExecuteAction::CreateRaw(this, &FUnrealBlueprintFormatterModule::ExecuteFormatAll, WeakBlueprintEditor),
			FCanExecuteAction::CreateRaw(this, &FUnrealBlueprintFormatterModule::CanFormatAll, WeakBlueprintEditor));

		FormatterCommandList->MapAction(
			FUnrealBlueprintFormatterCommands::Get().FormatSelected,
			FExecuteAction::CreateRaw(this, &FUnrealBlueprintFormatterModule::ExecuteFormatSelected, WeakBlueprintEditor),
			FCanExecuteAction::CreateRaw(this, &FUnrealBlueprintFormatterModule::CanFormatSelected, WeakBlueprintEditor));

		const TSharedRef<FExtender> Extender = MakeShared<FExtender>();
		Extender->AddToolBarExtension(
			"Asset",
			EExtensionHook::After,
			FormatterCommandList,
			FToolBarExtensionDelegate::CreateRaw(
				this,
				&FUnrealBlueprintFormatterModule::AddBlueprintToolbarButtons,
				WeakBlueprintEditor));
		return Extender;
	}

	void AddBlueprintToolbarButtons(FToolBarBuilder& ToolbarBuilder, TWeakPtr<FBlueprintEditor> WeakBlueprintEditor)
	{
		ToolbarBuilder.BeginSection("UnrealBlueprintFormatter");
		{
			ToolbarBuilder.AddToolBarButton(
				FUnrealBlueprintFormatterCommands::Get().FormatAll,
				NAME_None,
				TAttribute<FText>(),
				TAttribute<FText>(),
				FSlateIcon(FAppStyle::GetAppStyleSetName(), "GraphEditor.StraightenConnections"));

			ToolbarBuilder.AddToolBarButton(
				FUnrealBlueprintFormatterCommands::Get().FormatSelected,
				NAME_None,
				TAttribute<FText>(),
				TAttribute<FText>(),
				FSlateIcon(FAppStyle::GetAppStyleSetName(), "GraphEditor.AlignNodesLeft"));
		}
		ToolbarBuilder.EndSection();
	}

	void ExecuteFormatAll(TWeakPtr<FBlueprintEditor> WeakBlueprintEditor) const
	{
		const TSharedPtr<FBlueprintEditor> BlueprintEditor = WeakBlueprintEditor.Pin();
		if (!BlueprintEditor.IsValid())
		{
			return;
		}

		UEdGraph* Graph = BlueprintEditor->GetFocusedGraph();
		if (!Graph)
		{
			return;
		}

		Graph->Modify();
		FUnrealBlueprintGraphFormatService::LayoutEntireGraph(Graph);
	}

	void ExecuteFormatSelected(TWeakPtr<FBlueprintEditor> WeakBlueprintEditor) const
	{
		const TSharedPtr<FBlueprintEditor> BlueprintEditor = WeakBlueprintEditor.Pin();
		if (!BlueprintEditor.IsValid())
		{
			return;
		}

		UEdGraph* Graph = BlueprintEditor->GetFocusedGraph();
		const TSharedPtr<SGraphEditor> GraphEditor = BlueprintEditor->GetFocusedGraphEditor();
		if (!Graph || !GraphEditor.IsValid())
		{
			return;
		}

		TArray<UEdGraphNode*> SelectedNodes;
		const FGraphPanelSelectionSet Selection = GraphEditor->GetSelectedNodes();
		for (UObject* SelectedObject : Selection)
		{
			if (UEdGraphNode* SelectedNode = Cast<UEdGraphNode>(SelectedObject))
			{
				SelectedNodes.Add(SelectedNode);
			}
		}

		if (SelectedNodes.Num() == 0)
		{
			return;
		}

		Graph->Modify();
		FUnrealBlueprintGraphFormatService::LayoutSelectedNodes(Graph, SelectedNodes);
	}

	bool CanFormatAll(TWeakPtr<FBlueprintEditor> WeakBlueprintEditor) const
	{
		const TSharedPtr<FBlueprintEditor> BlueprintEditor = WeakBlueprintEditor.Pin();
		return BlueprintEditor.IsValid() && BlueprintEditor->GetFocusedGraph() != nullptr;
	}

	bool CanFormatSelected(TWeakPtr<FBlueprintEditor> WeakBlueprintEditor) const
	{
		const TSharedPtr<FBlueprintEditor> BlueprintEditor = WeakBlueprintEditor.Pin();
		if (!BlueprintEditor.IsValid() || BlueprintEditor->GetFocusedGraph() == nullptr)
		{
			return false;
		}

		const TSharedPtr<SGraphEditor> GraphEditor = BlueprintEditor->GetFocusedGraphEditor();
		return GraphEditor.IsValid() && GraphEditor->GetNumberOfSelectedNodes() > 0;
	}

private:
	FBlueprintEditorModule::FBlueprintEditorToolbarExtender BlueprintEditorToolbarExtender;
};

IMPLEMENT_MODULE(FUnrealBlueprintFormatterModule, UnrealBlueprintFormatter)

#undef LOCTEXT_NAMESPACE
