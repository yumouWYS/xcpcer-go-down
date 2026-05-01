$files = @(
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/core/game_context.h',
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/scene/game_scene/game_scene.cpp',
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/scene/game_scene/game_scene.h',
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/player/player.cpp',
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/scene/death_scene/death_scene.cpp',
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/scene/win_scene/win_scene.cpp',
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/scene/select_level_scene/select_level_scene.cpp',
    'C:/Users/刘佳/Desktop/新建文件夹/xcpxer-go-down/project/binary/scene/select_items_scene/select_items_scene.cpp'
)
foreach ($f in $files) {
    if (Test-Path $f) {
        $content = Get-Content -Path $f -Raw
        $utf8Bom = New-Object System.Text.UTF8Encoding $true
        [System.IO.File]::WriteAllText($f, $content, $utf8Bom)
        Write-Host "Converted: $f"
    }
}
