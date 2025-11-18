@echo off
echo Initializing Git repository...
git init

echo Adding files to repository...
git add .

echo Committing files...
git commit -m "Initial commit: Micro Options Market Maker with order book, matching engine and market maker strategy"

echo Renaming master branch to main...
git branch -M main

echo Please enter your GitHub username:
set /p github_username=

echo Setting remote origin... 
echo Please make sure you have created a repository named 'Micro-Options-Market-Maker' on GitHub
git remote add origin https://github.com/%github_username%/Micro-Options-Market-Maker.git

echo Pushing to GitHub...
git push -u origin main

echo.
echo Upload complete! Please check your GitHub repository.
pause