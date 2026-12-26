# Overlay Switcher

Configures a GSE game folder for any supported Special K / ReShade / native overlay / ReShade addon combination, and backs up/restores original files.

Quick start:

1. Run `overlay_switcher.bat` with no arguments for the interactive menu.
2. Or use the command line:

```bat
overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Status
overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Tool skif+reshade -Overlay addon -ProxyDll d3d9.dll
overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Restore
```

Supported tool values: `none`, `specialk-proxy`, `specialk-proxy+reshade`, `skif`, `skif+reshade`, `skif+reshade-proxy`, `reshade-proxy`.

Supported overlay values: `native`, `addon`, `both`.

See [README.overlay_combinations.md](../../post_build/README.overlay_combinations.md) for the full combination matrix, manual instructions, and troubleshooting.
