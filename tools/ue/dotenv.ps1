# Reads a .env file the way og (tools/og/secrets.py parse_env) and a shell or dotenv loader do, so
# every script sees the same values (issue #165): blank lines and # comments are skipped, an
# `export ` prefix is dropped, a quoted value keeps everything inside its quotes, and an unquoted
# value loses a trailing ` # comment`. Nothing is printed. Dot-sourced by env.ps1 and release.ps1.

function ConvertFrom-DotEnv([string[]]$Lines) {
    $out = [ordered]@{}
    foreach ($raw in $Lines) {
        $line = $raw.Trim()
        if (-not $line -or $line.StartsWith('#')) { continue }
        if ($line -match '^export[ \t]+(.*)$') { $line = $Matches[1].TrimStart() }
        $eq = $line.IndexOf('=')
        if ($eq -lt 1) { continue }
        $key = $line.Substring(0, $eq).Trim()
        $val = $line.Substring($eq + 1).Trim()
        if (-not $key) { continue }
        $q = if ($val.Length -gt 0) { $val[0] } else { '' }
        if (($q -eq '"' -or $q -eq "'") -and $val.IndexOf($q, 1) -gt 0) {
            $val = $val.Substring(1, $val.IndexOf($q, 1) - 1)
        } else {
            $val = ($val -split '\s+#', 2)[0].Trim()
        }
        $out[$key] = $val
    }
    $out
}

function Read-DotEnv([string]$EnvFile) {
    if (-not (Test-Path -LiteralPath $EnvFile)) { return [ordered]@{} }
    ConvertFrom-DotEnv @(Get-Content -LiteralPath $EnvFile)
}
