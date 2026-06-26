# Git Operation Record

## Checkpoint 1

```powershell
git --version
git config --global user.name
git config --global user.email
git init
git add .
git commit -m "添加功能：文件读取、基础格式排版、冗余格式清理，AI开发日志初稿"
git reset
git checkout -- src\main.cpp AI_DEVELOPMENT_LOG.md
git log --oneline --decorate -5
git status
```

## Checkpoint 2

```powershell
git checkout -b feature
git branch
git add .
git commit -m "feature 添加功能：字数统计、自定义标题正文格式，完善系统菜单，更新AI开发日志"
git checkout master
git merge feature
git branch -d feature
git branch
git status
```

## GitHub Publishing

```powershell
gh auth status
gh repo create panghanquan20-jpg/tech-doc-formatter-cpp --public --source . --remote origin --push
git remote -v
```
