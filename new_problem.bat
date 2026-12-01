@echo off
rem new_problem.bat -- launcher for new_problem.ps1 (bypasses execution policy
rem for this invocation only; no system setting is changed).
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0new_problem.ps1" %*
