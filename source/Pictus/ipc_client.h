#ifndef PICTUS_IPC_CLIENT_H
#define PICTUS_IPC_CLIENT_H

#include <string>

namespace IPC
{
	bool SendOpenFile(const wchar_t* className, const std::string& path);
}

#endif
