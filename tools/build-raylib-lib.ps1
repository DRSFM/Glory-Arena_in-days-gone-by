$ErrorActionPreference = "Stop"

$workspaceRoot = Split-Path -Parent $PSScriptRoot
$msbuildPath = "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
$projectPath = Join-Path $workspaceRoot "vendor\raylib\projects\VS2022\raylib\raylib.vcxproj"

if (-not (Test-Path $msbuildPath)) {
    throw "MSBuild.exe was not found at: $msbuildPath"
}

if (-not (Test-Path $projectPath)) {
    throw "raylib.vcxproj was not found at: $projectPath"
}

$psi = New-Object System.Diagnostics.ProcessStartInfo
$psi.FileName = $msbuildPath
$psi.Arguments = "`"$projectPath`" /p:Configuration=Release /p:Platform=x64 /m"
$psi.WorkingDirectory = $workspaceRoot
$psi.UseShellExecute = $false
$psi.RedirectStandardOutput = $true
$psi.RedirectStandardError = $true
$psi.Environment.Clear()

$seen = @{}
foreach ($entry in [System.Environment]::GetEnvironmentVariables("Process").GetEnumerator()) {
    $key = [string]$entry.Key
    $lower = $key.ToLowerInvariant()

    if ($seen.ContainsKey($lower)) {
        continue
    }

    if ($lower -eq "path") {
        $psi.Environment["Path"] = [string]$entry.Value
        $seen[$lower] = $true
        continue
    }

    $psi.Environment[$key] = [string]$entry.Value
    $seen[$lower] = $true
}

$process = [System.Diagnostics.Process]::Start($psi)
$stdout = $process.StandardOutput.ReadToEnd()
$stderr = $process.StandardError.ReadToEnd()
$process.WaitForExit()

if ($stdout) {
    Write-Output $stdout
}

if ($stderr) {
    Write-Error $stderr
}

if ($process.ExitCode -ne 0) {
    exit $process.ExitCode
}

$outputLib = Join-Path $workspaceRoot "vendor\raylib\projects\VS2022\raylib\build\raylib\bin\x64\Release\raylib.lib"
if (Test-Path $outputLib) {
    Write-Host "raylib static library ready: $outputLib"
}
