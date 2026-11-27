#include "error.h"



void promptMessage(std::string _func, HRESULT _result, std::string _msg)
{
	std::string display = _func + " failed with error " 
		+ std::to_string(static_cast<long long>(_result)) + ": " + std::string(_msg);
	MessageBoxW(NULL, std::wstring(display.begin(), display.end()).c_str(), L"Error", MB_OK);
}


void errorGeneral(const std::string& _func, const std::string& _msg)
{
	promptMessage(_func, 0, _msg);
}


void errorWin(const std::string& _func)
{
	LPWSTR msg_buf = 0;
    DWORD result = GetLastError(); 

	FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, result, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), msg_buf, 0, NULL );
	std::wstring wmsg = std::wstring(msg_buf);
	std::string msg = std::string(wmsg.begin(), wmsg.end());
	promptMessage(_func, static_cast<HRESULT>(result), msg);

	LocalFree((LPVOID)msg_buf);
}

#ifdef DXERROR
void errorDX(const std::string& _func, HRESULT _result)
{
	std::string msg;

	switch(_result)
	{
		
#define DXERRMSG(x) case (x): msg.append(#x); break;
		DXERR(DXERRMSG)
#undef  DXERRMSG
	default:
		msg.append("UNKNOWN_ERROR");
	}
	
	promptMessage(_func, _result, msg);
}
#endif