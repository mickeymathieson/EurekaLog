
#ifdef EUREKALOG
#include "EComponent.hpp"
#endif

#ifdef EUREKALOG
void __fastcall UploadBugReport(const void* ACustom, Eexception::TEurekaExceptionInfo* const AExceptionInfo,
  bool& AHandle, bool& ACallNextHandler)
{
	try
	{
		// Get current bug report file
		String LocalBugReportFileName = AExceptionInfo->ExpandEnvVars(AExceptionInfo->Options->OutputLogFile(""));

		//  Should not trigger if file missing
		if (!Sysutils::FileExists(LocalBugReportFileName))
			return;

		// Copy to network folder
		// Make filename unique to avoid overwriting old reports:
		String destFile = cur_dir + Sysutils::ExtractFileName(LocalBugReportFileName);
		String path = Sysutils::ExtractFilePath(destFile); // "N:\BugReports\"
		String ext = Sysutils::ExtractFileExt(destFile); // ".el"
		String baseName = Sysutils::ChangeFileExt(Sysutils::ExtractFileName(destFile), "");

		// Add timestamp:
		String timestamp = FormatDateTime("YYYYMMDD_HHNNSS", Now());

		// Reassemble:
		destFile = path + baseName + "_" + auser.Trim() + "_" + timestamp + ext;
		Win32Check(CopyFile(PChar(LocalBugReportFileName.c_str()), PChar(destFile.c_str()), False));
	}
	catch (...)
	{
		// Never throw from exception handler
	}

	// AHandle = false          ? let EurekaLog continue normally
	// ACallNextHandler = true  ? call next registered handler
	AHandle = true;
	ACallNextHandler = true;
}

// ---------------------------------------------------------------------------
struct TRegisterExceptionNotify
{
	__fastcall TRegisterExceptionNotify()
	{
		Eevents::RegisterEventExceptionNotify(NULL, // ACustom — no custom data
		  UploadBugReport); // handler function
	}
} _RegisterExceptionNotify;
#endif
