#pragma once

// Returns path of the autosave file used for crash recovery
CString GetCrashRecoveryPath();

// Creates the recovery directory if it does not exist
void EnsureRecoveryDir();

// Installs the unhandled-exception filter (exception crashes only)
void InstallCrashRecoveryHandler();

// Spawns a hidden watchdog process that restarts this app if it dies unexpectedly
void SpawnWatchdog();

// Watchdog entry: blocks until parent process exits, then restarts if needed.
// Call only when IsWatchdogMode() is true.
void RunWatchdog(LPCTSTR lpszCmdLine);

// Returns TRUE if this process was started in watchdog mode (/watchdog flag)
BOOL IsWatchdogMode(LPCTSTR lpszCmdLine);

// Checks for a recovery file left by a previous unclean exit.
// Shows a prompt and returns TRUE if the user wants to restore.
// Deletes the recovery file when user declines.
BOOL CheckCrashRecovery();

// Deletes the recovery file (call on clean exit so next launch skips recovery).
void CleanupCrashRecoveryFiles();
void WriteAutosaveLog(LPCTSTR szMsg);
