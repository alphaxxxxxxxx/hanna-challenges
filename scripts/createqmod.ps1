$ErrorActionPreference = "Stop"

$manifest = Join-Path $PSScriptRoot "../mod.template.json"
$manifest = [System.IO.Path]::GetFullPath($manifest)
$modJson = Join-Path (Split-Path $manifest) "mod.json"

if (-not (Test-Path $manifest)) {
    throw "mod.template.json is missing."
}

# QPM resolves dependency metadata and generates the final manifest.
qpm qmod manifest
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

if (-not (Test-Path $modJson)) {
    throw "QPM did not generate mod.json."
}

$data = Get-Content $modJson -Raw | ConvertFrom-Json
$files = @($modJson)

foreach ($entry in @($data.modFiles) + @($data.libraryFiles) + @($data.lateModFiles)) {
    if ([string]::IsNullOrWhiteSpace($entry)) { continue }
    $candidate = Join-Path (Join-Path (Split-Path $manifest) "build") $entry
    if (-not (Test-Path $candidate)) {
        $candidate = Join-Path (Join-Path (Split-Path $manifest) "extern/libs") $entry
    }
    if (-not (Test-Path $candidate)) {
        throw "QMOD input not found: $entry"
    }
    $files += $candidate
}

$output = Join-Path (Split-Path $manifest) "$($data.name).qmod"
if (Test-Path $output) { Remove-Item $output -Force }
Compress-Archive -Path $files -DestinationPath $output -Force
Write-Host "Created $output"
