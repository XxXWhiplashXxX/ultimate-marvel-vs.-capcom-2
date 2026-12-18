#!/bin/bash
# merge_original.sh TAG: brings the original project's release TAG into the mod, keeping the mod's own changes.
# It makes one new commit and prints nothing but problems; the mod's files are left alone if anything doesn't fit.
set -euo pipefail                       # stop at the first thing that goes wrong
tag="$1"                                # the original's release, as 0.9.12

start=$(git rev-parse HEAD)             # the mod as it is now
base=$(sed -n 2p mod/original.txt)      # the original's commit the mod already has
new=$(git rev-parse "$tag^{commit}")    # the original's commit for the new release

# The new release has to come after the one the mod has, or comparing the two makes no sense
if ! git merge-base --is-ancestor "$base" "$new"; then
    echo "The original's $tag does not follow on from $base, so it can't be merged by itself."
    exit 1
fi

# snapshot COMMIT PARENT...: that commit's files, but with the mod's own .github folder. The original's automatic
# jobs are for the original's page, and GitHub doesn't let a job like this one change them
snapshot() {
    local from="$1" parents=() p
    shift
    for p in "$@"; do parents+=(-p "$p"); done
    export GIT_INDEX_FILE="$(git rev-parse --git-dir)/mod-index"    # a list of files of its own, not the real one
    rm -f "$GIT_INDEX_FILE"
    git read-tree "$from"                                           # all of that commit's files
    git rm -r -q -f --cached --ignore-unmatch .github                  # without its .github
    git read-tree --prefix=.github/ "$start:.github"                # with the mod's
    git commit-tree "$(git write-tree)" ${parents[@]+"${parents[@]}"} -m snapshot
    rm -f "$GIT_INDEX_FILE"
    unset GIT_INDEX_FILE
}

old_side=$(snapshot "$base")            # the original, before
mod_side=$(snapshot "$start" "$old_side")   # before, plus the mod's changes
new_side=$(snapshot "$new" "$old_side")     # before, plus the original's changes

# Git puts both sets of changes together. It stops if both changed the same lines
git checkout -q --detach "$mod_side"
if ! git merge -q --no-ff -m merged "$new_side" > /dev/null 2>&1; then
    echo "The mod and the original's $tag both changed the same lines in:"
    git diff --name-only --diff-filter=U
    git merge --abort 2> /dev/null || git reset -q --hard
    git checkout -q --detach "$start"
    exit 1
fi
files=$(git rev-parse 'HEAD^{tree}')    # the two together

# One commit on top of the mod, with the original's new place noted down for next time
git checkout -q --detach "$start"
git read-tree -u --reset "$files"
printf '%s\n%s\n' "$tag" "$new" > mod/original.txt
git add mod/original.txt
git commit -q -m "Update to the original's $tag" \
    -m "Brings in https://github.com/gibletto/mvc2-naomi-dc up to ${new::7}, with the mod's changes kept."
