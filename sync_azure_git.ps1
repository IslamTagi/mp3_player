Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
$refs = git for-each-ref --format="%(refname:short)" refs/remotes/azure/
foreach ($ref in $refs) {
    $localBranch = $ref -replace '^azure/', ''
    git branch --track $localBranch $ref 2>$null
}
git push origin --mirror