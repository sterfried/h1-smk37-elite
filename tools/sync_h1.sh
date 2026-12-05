#!/bin/sh
# Bring h1's updates (github.com/jakehandy/h1, main) into this repo.
#
#   tools/sync_h1.sh            a branch h1-sync/<h1's commit> with h1's main merged into this one, and the tests
#   tools/sync_h1.sh --push     the same, then the branch pushed and a pull request opened (gh)
#   tools/sync_h1.sh --no-test  without the tests (the GitHub workflow runs them itself)
#
# This repo is h1 with the SMK-37 Elite port on top, so h1's commits merge in as they are. The one conflict that comes
# every time h1 moves its fm1-base is the base: ours is fm1-base's smk37-inhouse (main with the SMK-37 board). When
# smk37-inhouse already holds the commit h1 moved to, the newest smk37-inhouse is taken; when it does not yet, the
# base is left as a conflict to look at. This repo is the SMK-37 Elite's only, so two more are settled by themselves:
# a file this repo removed as the FM-1's (the browser simulator's rfm1 port, say) stays removed when h1 changes it,
# and the files written for the Elite in place of h1's FM-1 ones (KEEP_OURS, below) keep this repo's version. Any
# other conflict is left for a hand merge: the branch stays checked out, and `git status` lists the files.
#
# Exit status: 0 nothing new from h1, 10 a branch with h1's updates (tested unless --no-test), 3 conflicts left,
# anything else a failure (the tests' own).
set -eu
cd "$(dirname "$0")/.."
UPSTREAM=${H1_UPSTREAM:-https://github.com/jakehandy/h1}
KEEP_OURS="README.md docs/RELEASE-CHECKLIST.md fmhub.json tools/hub_card.py docs/img/hub-card.webp"   # the Elite's own, in place of h1's FM-1 ones
push=0 test=1
for a in "$@"; do
    case "$a" in
        --push) push=1 ;;
        --no-test) test=0 ;;
        *) echo "sync_h1: $a? (--push, --no-test)" >&2; exit 2 ;;
    esac
done
if [ -n "$(git status --porcelain --untracked-files=no)" ]; then
    echo "sync_h1: the working tree has changes: commit or stash them first" >&2
    exit 2
fi

git fetch --quiet "$UPSTREAM" main
up=$(git rev-parse FETCH_HEAD)
short=$(git rev-parse --short=7 "$up")
branch="h1-sync/$short"
if git merge-base --is-ancestor "$up" HEAD; then
    if [ "$(git rev-parse --abbrev-ref HEAD)" != "$branch" ]; then
        echo "sync_h1: nothing new from h1 (its main is $short, already in $(git rev-parse --abbrev-ref HEAD))"
        exit 0
    fi
    echo "sync_h1: $branch already has h1 $short merged (by hand): on to the tests and the push"
elif ! { echo "sync_h1: h1's main is $short; new since this branch:"
         git log --oneline --no-decorate "HEAD..$up" | sed 's/^/  /'
         git checkout --quiet -B "$branch"
         git merge --no-ff --no-edit -m "Merge h1 $short (jakehandy/h1 main) into the SMK-37 Elite port" "$up" >/dev/null 2>&1; }; then
    if git diff --name-only --diff-filter=U | grep -qx base; then
        theirs=$(git ls-tree "$up" base | awk '{print $3}')
        git submodule update --init --recursive --quiet base 2>/dev/null || true
        if [ "$(git -C base rev-parse --is-shallow-repository)" = true ]; then
            git -C base fetch --quiet --unshallow origin
        fi
        git -C base fetch --quiet origin \
            +main:refs/remotes/origin/main +smk37-inhouse:refs/remotes/origin/smk37-inhouse
        inh=$(git -C base rev-parse origin/smk37-inhouse)
        if git -C base merge-base --is-ancestor "$theirs" "$inh" 2>/dev/null; then
            git -C base checkout --quiet "$inh"
            git -C base submodule update --init --recursive --quiet
            git add base
            echo "sync_h1: base: h1 moved fm1-base to $(echo "$theirs" | cut -c1-7); smk37-inhouse $(echo "$inh" | cut -c1-7) has it, so the base is that"
        else
            echo "sync_h1: base: h1 moved fm1-base to $(echo "$theirs" | cut -c1-7), which smk37-inhouse does not have yet"
        fi
    fi
    # removed here as the FM-1's, changed by h1: it stays removed (git status: DU, deleted by us)
    git status --porcelain | sed -n 's/^DU //p' | while IFS= read -r f; do
        git rm --quiet -- "$f"
        echo "sync_h1: $f: removed here (the FM-1's), changed by h1: kept removed"
    done
    for f in $KEEP_OURS; do
        if git diff --name-only --diff-filter=U | grep -qx "$f"; then
            git checkout --quiet --ours -- "$f"
            git add -- "$f"
            echo "sync_h1: $f: the Elite's own: kept this repo's (h1's change is to its FM-1 one; look at it for news)"
        fi
    done
    left=$(git diff --name-only --diff-filter=U)
    if [ -n "$left" ]; then
        echo "sync_h1: conflicts to merge by hand, on branch $branch:"
        echo "$left" | sed 's/^/  /'
        echo "sync_h1: resolve them, git add them and git commit; then run this again on the branch (with --push"
        echo "         to push it and open the pull request): it runs the tests first"
        exit 3
    fi
    git commit --quiet --no-edit
fi
echo "sync_h1: merged h1 $short on branch $branch"

if [ "$test" = 1 ]; then
    sh tests/run_tests.sh                        # the SMK-37 Elite (app/fm1.toml's board)
fi
if [ "$push" = 1 ]; then
    git push --quiet --force-with-lease origin "$branch"
    if ! gh pr view "$branch" --json number >/dev/null 2>&1; then
        gh pr create --head "$branch" --base main --title "h1 $short" --body "h1's main ($UPSTREAM/commit/$up) merged into the SMK-37 Elite port by tools/sync_h1.sh.

New from h1:
$(git log --format='- %s' "HEAD^1..$up" | head -40)"
    fi
fi
exit 10
