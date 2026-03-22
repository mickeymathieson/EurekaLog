#ifndef BugReportSenderH
#define BugReportSenderH

#include <ESend.hpp>     // TELUniversalSender, RegisterSender
#include <EModules.hpp>  // CurrentEurekaLogOptions
#include <ETypes.hpp>    // TSendResult constants

class TDBUpload : public TELUniversalSender
{
private:
	__fastcall TResponse SendMessage(void);
    UnicodeString __fastcall GetMessage(void){return String("");};
};

#endif
