[CmdletBinding(PositionalBinding = $false)]
param(
    [string]$Pick,
    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]]$Terms
)

$Query = ($Terms -join ' ').Trim()

$root = $PSScriptRoot
$questions = Get-Content (Join-Path $root 'questions.json') -Raw -Encoding UTF8 | ConvertFrom-Json
$interactive = -not $Query

function Copy-Question($q) {
    $code = Get-Content (Join-Path $root $q.file) -Raw -Encoding UTF8
    Set-Clipboard -Value $code
    $lines = ($code -split "`n").Count
    Write-Host ""
    Write-Host "  Copied Q$($q.id) : $($q.title) ($lines lines) to clipboard." -ForegroundColor Green
    Write-Host ""
}

$Prompt = 'Analyze the following question and based on the question provide a code in C++. Do not include any modern cpp techniques or libraries in the code and prefer a more traditional approach for writing the code. Ensure the code is fit for a Lab Practical Examination (length wise) and also ensure that it is not too advanced of a code. Do not include any comments in the code itself, and rather prefer attaching any explanations at the end of the code as comments. This is for practice purposes. Make no mistakes.'

function Copy-Prompt($q) {
    $text = $Prompt + "`n`nQuestion (" + $q.title + "):`n" + $q.statement
    Set-Clipboard -Value $text
    Write-Host ""
    Write-Host "  Copied the practice prompt for Q$($q.id) : $($q.title) to clipboard." -ForegroundColor Green
    Write-Host ""
}

Write-Host ""
Write-Host "  AI Lab Exam - C++ code finder ($($questions.Count) questions)" -ForegroundColor Cyan
Write-Host "  Type keywords from the question (e.g. 'a* ambulance', 'pso traffic', 'csp map'),"
Write-Host "  a question number (e.g. 23 or 6b), 'all' to list everything, or 'q' to quit."

while ($true) {
    if (-not $Query) {
        Write-Host ""
        $Query = Read-Host "Search"
    }
    $Query = $Query.Trim()
    if ($Query -eq 'q' -or $Query -eq 'quit' -or $Query -eq 'exit') { break }
    if ($Query -eq '') { $Query = $null; continue }

    $direct = $questions | Where-Object { $_.id -ieq ($Query -replace '^[qQ]', '') }
    if ($direct) {
        $hits = @($direct)
    } elseif ($Query -ieq 'all') {
        $hits = @($questions)
    } else {
        $words = $Query.ToLower().Split(' ', [System.StringSplitOptions]::RemoveEmptyEntries)
        $hits = @($questions | Where-Object {
            $text = ($_.title + ' ' + $_.statement).ToLower()
            -not ($words | Where-Object { -not $text.Contains($_) })
        })
    }

    if ($hits.Count -eq 0) {
        Write-Host "  No question matches '$Query'. Try fewer or different keywords." -ForegroundColor Yellow
        if (-not $interactive) { break }
        $Query = $null
        continue
    }

    Write-Host ""
    for ($i = 0; $i -lt $hits.Count; $i++) {
        Write-Host ("  [{0,2}]  Q{1,-3} {2}" -f ($i + 1), $hits[$i].id, $hits[$i].title)
    }

    if ($Pick) {
        $choice = $Pick
    } elseif ($hits.Count -eq 1 -and -not $interactive) {
        $choice = '1'
    } else {
        Write-Host ""
        $choice = Read-Host "Enter number to copy code, or number + p for the prompt (e.g. 1p)"
    }

    $n = 0
    $wantPrompt = $choice -match '^\s*\d+\s*[pP]\s*$'
    $num = $choice -replace '[pP\s]', ''
    if ([int]::TryParse($num, [ref]$n) -and $n -ge 1 -and $n -le $hits.Count) {
        if ($wantPrompt) { Copy-Prompt $hits[$n - 1] } else { Copy-Question $hits[$n - 1] }
    } elseif ($choice) {
        Write-Host "  Invalid choice." -ForegroundColor Yellow
    }

    if (-not $interactive) { break }
    $Query = $null
}
