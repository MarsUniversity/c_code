# Git

- `git`
    - `fetch`: get chances from origin/main but don't merge them
    - `pull`: `fetch` + merge with your local code
    - `merge <branch> ...`: merge a branch into the current branch and ties the histories together nicely (non-distructive and history stays exactly as it happened)
    - `rebase <branch> ...`: puts commits on top of the current history so everything is one straight line. **Never** rebase a branch others are working on, it makes other copies diverge and causes problems. Only do it on branches only you are working on
    - `revert`: undo's a commit by adding a *new* commit that undoes the last commit. Safe choice on shared branches becuase history is preserved
    - `reset`: undo's a commit by removing the commit. This is dangerous on shared braches that have already merged those commits
    - `switch`: changes branches

    [Youtube summary](https://www.youtube.com/watch?v=eFqZD4n-pbE)

