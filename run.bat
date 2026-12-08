@echo off
title AI Lab Exam - Code Finder
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0search.ps1" %*
