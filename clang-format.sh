#!/usr/bin/env bash
set -euo pipefail

# Runs clang-format.exe from VSCode's extensions directory.
# To be run in Git Bash on Windows!

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel)"
EXT_DIR="$HOME/.vscode/extensions" # user's vscode extensions directory
MS_VERSION_REGEX='ms-vscode\.cpptools-([0-9]+)\.([0-9]+)\.([0-9]+)'
CLANG_FORMAT_FLAGS=()

declare -A ANSI
ANSI[RESET]='\e[0m'
ANSI[BLUE]='\e[0;38;2;115;186;238m'
ANSI[CYAN]='\e[0;38;2;183;230;238m'
ANSI[ERROR]='\e[0;38;2;243;5;47m'
ANSI[GREEN]='\e[0;38;2;82;205;88m'
ANSI[PINK]='\e[0;38;2;230;162;232m'

# Arguments:
#   $1  text to colorize
#   $2  color from ANSI table
COLORIZE() {
    printf '%b' "${ANSI[$2]}$1${ANSI[RESET]}"
}

TRIM() {
    local var="$*"
    var="${var#"${var%%[![:space:]]*}"}"
    var="${var%"${var##*[![:space:]]}"}"
    printf '%s' "$var"
}

USAGE() {
  echo "$(COLORIZE "Usage" "CYAN"): $0 <--dry-run|--apply> [--error-count N]" >&2
  echo "  $(COLORIZE "--dry-run" "CYAN")        Run clang-format without editing any files." >&2
  echo "                                        (recommend before running with $(COLORIZE "--apply" "CYAN"))" >&2
  echo "  $(COLORIZE "--apply" "CYAN")          Run clang-format and edit files in place." >&2
  echo "  $(COLORIZE "--error-count" "CYAN") $(COLORIZE "n" "BLUE")  Stop after n formatting errors (default: $(COLORIZE "20" "BLUE"))." >&2
  exit 1
}

ARGS() {
  local mode="" limit=""
  while (( $# )); do
    case "$1" in
      --dry-run|--apply)
        [[ -z "$mode" ]] || USAGE
        mode="$1"
        ;;
      --error-count)
        [[ -z "$limit" ]] || USAGE
        if [[ ! ${2:-} =~ ^0*([1-9][0-9]*)$ ]]; then
          echo "$(COLORIZE "Error" "ERROR"): $(COLORIZE "--error-count" "CYAN") requires a positive integer." >&2
          USAGE
        fi
        limit="${BASH_REMATCH[1]}"
        shift
        ;;
      *)
        echo "$(COLORIZE "Error" "ERROR"): Invalid argument '$(COLORIZE "$1" "CYAN")'." >&2
        USAGE
        ;;
    esac
    shift
  done

  MAX_ERRORS="${limit:-20}"

  case "$mode" in
    --dry-run)
      # --dry-run .. don't actually edit files
      # --Werror ... treat warnings as errors
      CLANG_FORMAT_FLAGS=("--dry-run" "--Werror")
      ;;
    --apply)
      # -i ......... in place file editing
      # --Werror ... treat warnings as errors
      CLANG_FORMAT_FLAGS=("--Werror" "-i")
      ;;
    *) USAGE ;;
  esac
}

# parse arguments
ARGS "$@"

# check for ms-vscode.cpptools extension
CLANG_FORMAT=""
if [ -d "$EXT_DIR" ]; then
    # get extension folders
    mapfile -t EXTS < <(find "$EXT_DIR" -mindepth 1 -maxdepth 1 -type d)
    # filter extension folders via regex
    EXTS_FILTERED=()
    for EXT_NAME in "${EXTS[@]}"; do
        if [[ $EXT_NAME =~ 'ms-vscode\.cpptools-[[:digit:]]+\.[[:digit:]]+\.[[:digit:]]+' ]]; then
            EXTS_FILTERED+=("$EXT_NAME")
        fi
    done
    # sort based on version number
    for EXT_NAME in "${EXTS[@]}"; do
        [[ "$EXT_NAME" =~ $MS_VERSION_REGEX ]] || continue
        # get captured version numbers
        MAJOR=$((10#${BASH_REMATCH[1]}))
        MINOR=$((10#${BASH_REMATCH[2]}))
        PATCH=$((10#${BASH_REMATCH[3]}))
        # sort list with insertions via major -> minor -> patch
        for ((i = 0; i < ${#EXTS_FILTERED[@]}; i++)); do
            CURRENT_EXT="${EXTS_FILTERED[i]}"
            [[ "$CURRENT_EXT" =~ $MS_VERSION_REGEX ]]
            CURRENT_MAJOR=$((10#${BASH_REMATCH[1]}))
            CURRENT_MINOR=$((10#${BASH_REMATCH[2]}))
            CURRENT_PATCH=$((10#${BASH_REMATCH[3]}))
            if   (( MAJOR != CURRENT_MAJOR )); then (( MAJOR > CURRENT_MAJOR )) && break
            elif (( MINOR != CURRENT_MINOR )); then (( MINOR > CURRENT_MINOR )) && break
            elif (( PATCH > CURRENT_PATCH ));  then break
            fi
        done
        # slice out existing element, insert into sorted spot
        EXTS_FILTERED=("${EXTS_FILTERED[@]:0:i}" "$EXT_NAME" "${EXTS_FILTERED[@]:i}")
    done
    # find the latest version installed
    LATEST_CPP_EXT=$(TRIM "${EXTS_FILTERED[0]:-}")
    echo "$(COLORIZE "ms-vscode.cpptools" "CYAN"):"
    if [[ -z "${LATEST_CPP_EXT:-}" ]]; then
        echo "  ...$(COLORIZE "not found" "ERROR")!";
    else
        echo "  $LATEST_CPP_EXT";
    fi
    # if found and clang-format.exe exists...
    if [ -n "$LATEST_CPP_EXT" ] && [ -f "$LATEST_CPP_EXT/LLVM/bin/clang-format.exe" ]; then
        CLANG_FORMAT="$LATEST_CPP_EXT/LLVM/bin/clang-format.exe" # set executable
    fi
fi

# %PATH%-based fallback if extension isn't installed
if [ -z "$CLANG_FORMAT" ]; then
    if command -v clang-format >/dev/null 2>&1; then
        CLANG_FORMAT="clang-format"
    else
        echo "$(COLORIZE "Error" "ERROR"): clang-format not found!" >&2
        echo "  * ms-vscode.cpptools extension is not installed" >&2
        echo "  * clang-format is not in %PATH%" >&2
        echo "" >&2
        echo "Please fix one of the above issues to continue." >&2
        exit 1
    fi
fi

echo "$(COLORIZE "clang-format" "CYAN"):"
echo "  $CLANG_FORMAT"

# find all .c and .h files and put into $FILES
mapfile -d '' FILES < <(
    find "$REPO_ROOT" \
        -type d \( -name .git -o -name Dolphin -o -name output -o -name build \) -prune -o \
        -type f \( -name "*.c" -o -name "*.h" \) -print0
)

if [ ${#FILES[@]} -eq 0 ]; then
    echo "$(COLORIZE "Error" "ERROR"): No source files found? This shouldn't happen..." >&2
    exit 1
fi

echo "Formatting $(COLORIZE "${#FILES[@]}" "PINK") files..."

# run clang-format on file list
ERROR_COUNT=0
FAILED=0

for FILE in "${FILES[@]}"; do
    # if the clang-format call fails...
    if ! OUTPUT=$("$CLANG_FORMAT" "${CLANG_FORMAT_FLAGS[@]}" "$FILE" 2>&1); then
        FAILED=1 # we have failed
        while IFS= read -r LINE; do
            # print out the error
            echo "$LINE" >&2
            # if the error matches clang-format's error message...
            if [[ "$LINE" == *"error: code should be clang-formatted"* ]]; then
                # increase error count
                ((++ERROR_COUNT))
                # if we have reached the max number of errors
                if [[ "$ERROR_COUNT" == "$MAX_ERRORS" ]]; then
                    echo "$(COLORIZE "Error" "ERROR"): Reached limit of $MAX_ERRORS formatting errors..." >&2
                    echo "       Stopping early!" >&2
                    exit 1
                fi
            fi
        done <<< "$OUTPUT"
    fi
done

if (( FAILED )); then
    exit 1
fi

echo "$(COLORIZE "Formatting complete" "GREEN")!"
