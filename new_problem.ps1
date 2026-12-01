# new_problem.ps1 -- AtCoder repo helper: create a contest folder and problem files.
#
# Usage:
#   .\new_problem.ps1 abc487 a b c     # individual letters
#   .\new_problem.ps1 abc487 a..e      # range with ".."
#   .\new_problem.ps1 abc487 a-e       # range with "-"
#   .\new_problem.ps1 abc487 a,b,c     # comma list (can be mixed)
#
# Or run new_problem.bat with the same arguments (it calls this script).
#
# - Contest name must look like abc487 / arc123 / agc070 (lowercase prefix + 3 digits).
# - Problem files are created as <contest>\<LETTER>.cpp (uppercase), copied from
#   template.cpp in the repo root when it exists.
# - Existing folders/files are reported and never overwritten.
# - A new contest folder also gets a README.md scaffold (results / notes).
# NOTE: This file is intentionally ASCII-only so Windows PowerShell 5.1 reads it
# correctly regardless of file encoding. Japanese scaffold text is built from
# Unicode code points below.

param(
    [Parameter(Position = 0)]
    [string]$Contest,

    [Parameter(Position = 1, ValueFromRemainingArguments = $true)]
    [string[]]$Specs
)

$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot

if ([string]::IsNullOrEmpty($Contest) -or $null -eq $Specs -or $Specs.Count -eq 0) {
    Write-Host "Usage: .\new_problem.ps1 <contest> <letters...>"
    Write-Host "  e.g. .\new_problem.ps1 abc487 a b c   /   .\new_problem.ps1 abc487 a..e"
    exit 1
}

# --- Contest name check -------------------------------------------------------
if ($Contest -notmatch '^(abc|arc|agc|ahc|awc)[0-9]{3}$') {
    Write-Host "Error: invalid contest name: '$Contest'" -ForegroundColor Red
    Write-Host "Expected format: abc487 / arc123 / agc070 (lowercase prefix + 3 digits)."
    exit 1
}

# --- Expand letter specs ------------------------------------------------------
$letters = New-Object System.Collections.Generic.List[string]

function Add-Letter([string]$c) {
    $u = $c.ToUpper()
    if (-not $letters.Contains($u)) { $letters.Add($u) }
}

function Add-Range([string]$from, [string]$to) {
    $s = [int][char]$from.ToLower()
    $e = [int][char]$to.ToLower()
    if ($s -gt $e) {
        Write-Host "Error: reversed range: '$from..$to'" -ForegroundColor Red
        return
    }
    for ($i = $s; $i -le $e; $i++) { Add-Letter ([string][char]$i) }
}

foreach ($spec in $Specs) {
    foreach ($part in ($spec -split ',')) {
        if ($part -match '^([a-zA-Z])\.\.([a-zA-Z])$') {
            Add-Range $Matches[1] $Matches[2]
        } elseif ($part -match '^([a-zA-Z])-([a-zA-Z])$') {
            Add-Range $Matches[1] $Matches[2]
        } elseif ($part -match '^[a-zA-Z]$') {
            Add-Letter $part
        } else {
            Write-Host "Error: invalid problem spec: '$part' (use a, a..e, a-e, or a,b,c)" -ForegroundColor Red
        }
    }
}

if ($letters.Count -eq 0) {
    Write-Host "Error: no valid problem letters given." -ForegroundColor Red
    exit 1
}

# --- Contest folder -----------------------------------------------------------
$created = New-Object System.Collections.Generic.List[string]
$existed = New-Object System.Collections.Generic.List[string]

$contestDir = Join-Path $root $Contest
if (Test-Path $contestDir) {
    Write-Host "Folder exists: $Contest/"
} else {
    New-Item -ItemType Directory -Path $contestDir | Out-Null
    Write-Host "Created folder: $Contest/"
    $created.Add("$Contest/")
}

# README scaffold for the contest folder (Japanese built from code points)
$contestReadme = Join-Path $contestDir 'README.md'
if (-not (Test-Path $contestReadme)) {
    $prefix = $Contest.Substring(0, 3).ToUpper()
    $number = $Contest.Substring(3, 3)
    $kekka = [string]::Concat([char]0x7D50, [char]0x679C)          # results label
    $rate  = [string]::Concat([char]0x30EC, [char]0x30FC, [char]0x30C8) # rating label
    $memo  = [string]::Concat([char]0x30E1, [char]0x30E2)          # notes heading
    $colon = [char]0xFF1A                                          # fullwidth colon
    $lines = @(
        "# $prefix $number",
        "",
        "- $kekka$colon",
        "- $rate$colon",
        "",
        "## $memo",
        ""
    )
    Set-Content -Path $contestReadme -Value $lines -Encoding UTF8
    Write-Host "Created file: $Contest/README.md"
    $created.Add("$Contest/README.md")
}

# --- Problem files ------------------------------------------------------------
$template = Join-Path $root 'template.cpp'
foreach ($letter in $letters) {
    $file = Join-Path $contestDir "$letter.cpp"
    if (Test-Path $file) {
        Write-Host "Exists: $Contest/$letter.cpp (skipped)"
        $existed.Add("$Contest/$letter.cpp")
    } else {
        if (Test-Path $template) {
            Copy-Item $template $file
        } else {
            $fallback = "#include <bits/stdc++.h>`nusing namespace std;`n`nint main() {`n    ios::sync_with_stdio(false);`n    cin.tie(nullptr);`n`n    return 0;`n}`n"
            Set-Content -Path $file -Value $fallback -Encoding UTF8 -NoNewline
        }
        Write-Host "Created file: $Contest/$letter.cpp"
        $created.Add("$Contest/$letter.cpp")
    }
}

# --- Summary ------------------------------------------------------------------
Write-Host ""
Write-Host "Summary: $($created.Count) created, $($existed.Count) already existed."
Write-Host "Next: open Sourcetree, Commit & Push when you are ready."
