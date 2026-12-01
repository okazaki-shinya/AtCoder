#!/usr/bin/env bash
# new_problem.sh -- AtCoder repo helper: create a contest folder and problem files.
#
# Usage:
#   ./new_problem.sh abc487 a b c     # individual letters
#   ./new_problem.sh abc487 a..e      # range with ".."
#   ./new_problem.sh abc487 a-e       # range with "-"
#   ./new_problem.sh abc487 a,b,c     # comma list (can be mixed)
#
# - Contest name must look like abc487 / arc123 / agc070 (lowercase prefix + 3 digits).
# - Problem files are created as <contest>/<LETTER>.cpp (uppercase), copied from
#   template.cpp in the repo root when it exists.
# - Existing folders/files are reported and never overwritten.
# - A new contest folder also gets a README.md scaffold (results / notes).

set -u
cd "$(dirname "$0")"

if [ $# -lt 2 ]; then
    echo "Usage: $0 <contest> <letters...>"
    echo "  e.g. $0 abc487 a b c   /   $0 abc487 a..e   /   $0 abc487 a-e"
    exit 1
fi

contest="$1"
shift

# --- Contest name check -------------------------------------------------------
if ! [[ "$contest" =~ ^(abc|arc|agc|ahc|awc)[0-9]{3}$ ]]; then
    echo "Error: invalid contest name: '$contest'" >&2
    echo "Expected format: abc487 / arc123 / agc070 (lowercase prefix + 3 digits)." >&2
    exit 1
fi

# --- Expand letter specs ------------------------------------------------------
char_code() { printf '%d' "'$1"; }
code_char() { printf "\\$(printf '%03o' "$1")"; }

letters=()
declare -A seen=()
add_letter() {
    local u
    u=$(printf '%s' "$1" | tr 'a-z' 'A-Z')
    if [ -z "${seen[$u]:-}" ]; then
        seen[$u]=1
        letters+=("$u")
    fi
}
add_range() { # $1=start letter, $2=end letter
    local s e i
    s=$(char_code "$1")
    e=$(char_code "$2")
    if [ "$s" -gt "$e" ]; then
        echo "Error: reversed range: '$1..$2'" >&2
        return
    fi
    for ((i = s; i <= e; i++)); do
        add_letter "$(code_char "$i")"
    done
}

for spec in "$@"; do
    IFS=',' read -ra parts <<< "$spec"
    for part in "${parts[@]}"; do
        if [[ "$part" =~ ^([a-zA-Z])\.\.([a-zA-Z])$ ]]; then
            add_range "${BASH_REMATCH[1]}" "${BASH_REMATCH[2]}"
        elif [[ "$part" =~ ^([a-zA-Z])-([a-zA-Z])$ ]]; then
            add_range "${BASH_REMATCH[1]}" "${BASH_REMATCH[2]}"
        elif [[ "$part" =~ ^[a-zA-Z]$ ]]; then
            add_letter "$part"
        else
            echo "Error: invalid problem spec: '$part' (use a, a..e, a-e, or a,b,c)" >&2
        fi
    done
done

if [ ${#letters[@]} -eq 0 ]; then
    echo "Error: no valid problem letters given." >&2
    exit 1
fi

# --- Contest folder -----------------------------------------------------------
created=()
existed=()

if [ -d "$contest" ]; then
    echo "Folder exists: $contest/"
else
    mkdir -p "$contest"
    echo "Created folder: $contest/"
    created+=("$contest/")
fi

# README scaffold for the contest folder
contest_readme="$contest/README.md"
if [ ! -e "$contest_readme" ]; then
    prefix=$(printf '%s' "${contest:0:3}" | tr 'a-z' 'A-Z')
    number="${contest:3:3}"
    {
        echo "# $prefix $number"
        echo
        echo "- 結果："
        echo "- レート："
        echo
        echo "## メモ"
        echo
    } > "$contest_readme"
    echo "Created file: $contest_readme"
    created+=("$contest_readme")
fi

# --- Problem files ------------------------------------------------------------
for letter in "${letters[@]}"; do
    file="$contest/$letter.cpp"
    if [ -e "$file" ]; then
        echo "Exists: $file (skipped)"
        existed+=("$file")
    else
        if [ -f template.cpp ]; then
            cp template.cpp "$file"
        else
            printf '#include <bits/stdc++.h>\nusing namespace std;\n\nint main() {\n    ios::sync_with_stdio(false);\n    cin.tie(nullptr);\n\n    return 0;\n}\n' > "$file"
        fi
        echo "Created file: $file"
        created+=("$file")
    fi
done

# --- Summary ------------------------------------------------------------------
echo
echo "Summary: ${#created[@]} created, ${#existed[@]} already existed."
echo "Next: open Sourcetree, Commit & Push when you are ready."
