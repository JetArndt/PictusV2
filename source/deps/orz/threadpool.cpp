#include "threadpool.h"

namespace Util {
	void Threadpool::AddTask(Task func) {
		std::lock_guard<std::mutex> l(m_mxTasks);
		m_tasks.push_back(func);
		m_cdWorkAvail.notify_all();
	}

	void Threadpool::JoinAll() {
		std::unique_lock<std::mutex> l(m_mxTasks);
		while (m_numRunning || !m_tasks.empty()) {
			m_cdIdle.wait(l);
		}
	}

	Threadpool::Threadpool(size_t numThreads)
	{
		m_threads.reserve(numThreads);
		for (size_t i = 0; i < numThreads; i++) {
			m_threads.emplace_back([this]() { Worker(); });
		}
	}

	Threadpool::~Threadpool() {
		JoinAll();
		{
			std::lock_guard<std::mutex> l(m_mxTasks);
			m_terminate = true;
			m_cdWorkAvail.notify_all();
		}
		for (auto& thread : m_threads) {
			if (thread.joinable()) {
				thread.join();
			}
		}
	}

	void Threadpool::Worker() {
		std::unique_lock<std::mutex> l(m_mxTasks);
		while(!m_terminate) {
			m_cdIdle.notify_all();
			while (m_tasks.empty() && !m_terminate) {
				m_cdWorkAvail.wait(l);
			}

			if (m_terminate) {
				return;
			}

			m_numRunning++;
			auto t = m_tasks.front();
			m_tasks.pop_front();
			l.unlock();
			t();
			l.lock();
			m_numRunning--;
		}
	}
}
