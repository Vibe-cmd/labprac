# Regenerates data.js (used by index.html) from questions.json and the codes folder.
# Run this after editing any file in codes\ or questions.json:
#   powershell -NoProfile -ExecutionPolicy Bypass -File build.ps1

$root = $PSScriptRoot
$questions = Get-Content (Join-Path $root 'questions.json') -Raw -Encoding UTF8 | ConvertFrom-Json

$items = foreach ($q in $questions) {
    $code = [System.IO.File]::ReadAllText((Join-Path $root $q.file), [System.Text.Encoding]::UTF8)
    [pscustomobject]@{
        id        = $q.id
        title     = $q.title
        statement = $q.statement
        file      = $q.file
        code      = $code
    }
}

$json = ConvertTo-Json -InputObject @($items) -Compress
$js = "window.QUESTIONS = $json;`n"
[System.IO.File]::WriteAllText((Join-Path $root 'data.js'), $js, (New-Object System.Text.UTF8Encoding($false)))
Write-Host "data.js written with $(@($items).Count) questions."
