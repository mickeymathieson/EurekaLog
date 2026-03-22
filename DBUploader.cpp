#ifdef EUREKALOG
#include "DBUploader.h"

struct TRegisterUpload {
	__fastcall TRegisterUpload() {
		RegisterSenderFirst(__classid(TDBUpload));
		CurrentEurekaLogOptions()->SenderClasses = TDBUpload::ClassName();
	}
} _RegisterDialog;

TResponse __fastcall TDBUpload::SendMessage(void)
{

	TResponse Result;
	memset(&Result, 0, sizeof(Result));

	try {
		// Usually there is only one file (.elp), but it can be multiple files -
		// it depends on your project options.

		String destFolder = "N:\\BugReports\\" + BugID + "\\";
	   //ForceDirectories(destFolder);

		for (int x = 0; x < AttachedFiles->Count; x++) {
			String srcFile  = AttachedFiles->Strings[x];
			String destFile = destFolder + Sysutils::ExtractFileName(srcFile);
			Win32Check(CopyFile(srcFile.c_str(), destFile.c_str(), False));
        }

		// You can also use various properties of the sender class:
		// BugID, Message, BugType, BugText, BugReportText, BugCallStack,
        // BugLocation, BugAppVersion, StepsToReproduce, UserEMail, etc.
		// You can even cast ExceptionInfo to TEurekaExceptionInfo.
		// Note: these properties are only populated during exception processing.
        // If you call send code manually, they may be empty.

        // Indicate success
		Result.SendResult = srSent;

        // Optional: store the ID of the upload in the response.
		// For numeric IDs:
		// Result.IssueID     = Int64(...);
        // Result.IssueIDType = iitInteger;
        // For text IDs:
        // Result.IssueIDStr  = "...";

		// To indicate failure:
        // Result.SendResult  = srUnknownError;
        // Result.ErrorCode   = Integer(GetLastError());
		// Result.IssueIDType = iitWin32;
		// Result.ErrorMessage = "Unable to connect to the server";

	} catch (EOSError &e) {
	   //	Finalize(Result);
		memset(&Result, 0, sizeof(Result));
		Result.SendResult  = srUnknownError;
        Result.ErrorMessage = e.Message;
        Result.ErrorCode   = Integer(e.ErrorCode);
		Result.IssueIDType = iitWin32;

	} catch (Exception &e) {

		memset(&Result, 0, sizeof(Result));
		Result.SendResult   = srUnknownError;
		Result.ErrorMessage = e.Message;
    }

	return Result;
}
#endif


