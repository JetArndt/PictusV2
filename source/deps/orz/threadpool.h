#ifndef ORZ_THREADPOOL_H
#define ORZ_THREADPOOL_H

#include <condition_variable>
#include <functional>
#include <list>
#include <mutex>
#include <thread>
#include <vector>

namespace Util {
	class Threadpool {
	public:
		typedef std::function<void()> Task;
		void AddTask(Task func);
		void JoinAll();

		explicit Threadpool(size_t numThreads);
		~Threadpool();

		Threadpool(const Threadpool&) = delete;
		Threadpool& operator=(const Threadpool&) = delete;

	private:
		void Worker();

		std::mutex m_mxTasks;
		std::condition_variable m_cdWorkAvail;
		std::condition_variable m_cdIdle;
		std::list<Task> m_tasks;
		std::vector<std::thread> m_threads;
		bool m_terminate = false;
		size_t m_numRunning = 0;
	};
}

#endif
