# Unreal Blueprint Formatter

Editor plugin for Unreal Engine **5.7+** that lays out Blueprint script graphs (exec-flow–aware spacing for AI-generated IR and manual **Format Graph**).

## Install

Copy the `UnrealBlueprintFormatter` folder into your project’s `Plugins/` directory (next to other plugins), or clone this repository and point your project’s `Plugins/UnrealBlueprintFormatter` at this folder.

Enable **Unreal Blueprint Formatter** under **Edit → Plugins**.

## Consumers

- **Unreal AI Editor** (separate plugin) uses `FUnrealBlueprintGraphFormatService` for `blueprint_apply_ir` auto-layout and `blueprint_format_graph`.

## API

- `FUnrealBlueprintGraphFormatService::LayoutAfterAiIrApply` — position nodes after IR apply when coordinates are default/zero.
- `FUnrealBlueprintGraphFormatService::LayoutEntireGraph` — full-graph layout pass.

See `Source/UnrealBlueprintFormatter/Public/BlueprintGraphFormatService.h`.

## License

MIT — see [LICENSE](LICENSE).
# ue-blueprint-formatter
