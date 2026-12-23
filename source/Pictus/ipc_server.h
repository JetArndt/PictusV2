#ifndef PICTUS_IPC_SERVER_H
#define PICTUS_IPC_SERVER_H

#include <memory>

namespace App
{
	class Viewer;
}

namespace IPC
{
	class OpenFileServer
	{
	public:
		explicit OpenFileServer(App::Viewer* viewer);
		~OpenFileServer();

		bool Create(const wchar_t* className);

	private:
		struct Impl;
		std::unique_ptr<Impl> m_impl;
	};
}

#endif
