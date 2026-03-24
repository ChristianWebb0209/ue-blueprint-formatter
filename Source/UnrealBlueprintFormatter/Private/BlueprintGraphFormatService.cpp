#include "BlueprintGraphFormatService.h"

#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"

namespace UnrealBlueprintFormatServicePriv
{
	static void LayoutNodesHorizontal(TArray<UEdGraphNode*>& Nodes, FUnrealBlueprintGraphFormatResult& OutResult)
	{
		Nodes.Sort([](UEdGraphNode* A, UEdGraphNode* B) {
			if (!A || !B)
			{
				return A < B;
			}
			return A->NodeGuid < B->NodeGuid;
		});
		int32 X = 0;
		const int32 DX = 400;
		for (UEdGraphNode* N : Nodes)
		{
			if (!N)
			{
				continue;
			}
			N->NodePosX = X;
			N->NodePosY = 0;
			X += DX;
			++OutResult.NodesPositioned;
		}
	}
}

FUnrealBlueprintGraphFormatResult FUnrealBlueprintGraphFormatService::LayoutAfterAiIrApply(
	UEdGraph* Graph,
	const TArray<UEdGraphNode*>& MaterializedNodes,
	const TArray<FUnrealBlueprintIrNodeLayoutHint>& Hints)
{
	FUnrealBlueprintGraphFormatResult R;
	if (!Graph || MaterializedNodes.Num() == 0)
	{
		return R;
	}

	bool bAllZeroHints = true;
	for (const FUnrealBlueprintIrNodeLayoutHint& H : Hints)
	{
		if (H.X != 0 || H.Y != 0)
		{
			bAllZeroHints = false;
			break;
		}
	}

	if (!bAllZeroHints && Hints.Num() == MaterializedNodes.Num())
	{
		for (int32 i = 0; i < MaterializedNodes.Num(); ++i)
		{
			UEdGraphNode* N = MaterializedNodes[i];
			if (!N)
			{
				continue;
			}
			N->NodePosX = Hints[i].X;
			N->NodePosY = Hints[i].Y;
			++R.NodesPositioned;
		}
		return R;
	}

	TArray<UEdGraphNode*> Copy = MaterializedNodes;
	UnrealBlueprintFormatServicePriv::LayoutNodesHorizontal(Copy, R);
	return R;
}

void FUnrealBlueprintGraphFormatService::LayoutEntireGraph(UEdGraph* Graph)
{
	if (!Graph)
	{
		return;
	}
	TArray<UEdGraphNode*> Nodes;
	for (UEdGraphNode* N : Graph->Nodes)
	{
		if (N)
		{
			Nodes.Add(N);
		}
	}
	FUnrealBlueprintGraphFormatResult Tmp;
	UnrealBlueprintFormatServicePriv::LayoutNodesHorizontal(Nodes, Tmp);
}
