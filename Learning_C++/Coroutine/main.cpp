#include <iostream>
//#include <generator>
#include <coroutine>
//#define LOGGING_ON
#ifdef LOGGING_ON
#define LOG std::cout << "=== " << __func__ << " ===\n"
#else
#define LOG ((void)0)
#endif // LOGGING_ON


using namespace std;

//generator<int> CoNumbers(int start, int end, int step = 1) {
//	for (int i = start; i < end; i += step) co_yield i;
//}

class Task {
public:
	struct promise_type
	{
		promise_type(){ LOG; }
		~promise_type() { LOG; }

		Task get_return_object() {
			LOG;
			auto handle = coroutine_handle<promise_type>::from_promise(*this);
			return { handle };
		}
		suspend_never initial_suspend() {
			LOG;
			return {};
		}
		suspend_always final_suspend()noexcept {
			LOG;
			return {};
		}
		void unhandled_exception() {
			LOG;
			terminate();
		}
		void return_void() {
			LOG;
		}
		suspend_always yield_value(int value) {
			LOG;
			m_val = value;
			return {};
		}
		int m_val{};
	};

	int getValue()const {
		return m_Handle.promise().m_val;
	}
	bool Done() const {
		return !m_Handle || m_Handle.done();
	}

	Task(const coroutine_handle<promise_type>& handle) : m_Handle{handle} {
		LOG;
	}
	
	void Resume() {
		LOG;
		if (m_Handle && !m_Handle.done()) {
			m_Handle.resume();
		}
	}
	~Task() {
		LOG;
		if (m_Handle) {
			m_Handle.destroy();
		}
	}
private:
	coroutine_handle<promise_type> m_Handle{};
};

Task CoGet() {
	LOG;
	for (int i = 0; i < 5; i++) {
		co_yield i;
	}
	co_return ;
}

int main() {

	_CrtSetDbgFlag(_CrtSetDbgFlag(_CRTDBG_REPORT_FLAG) | _CRTDBG_LEAK_CHECK_DF);
	cout << "[main] Calling coroutine" << endl;
	auto task = CoGet();
	cout << "[main] Resuming coroutine" << endl;
	while (!task.Done()) {
		cout << task.getValue() << " ";
		task.Resume();
	}
	//cout << "Result: " << task.getValue() << endl;
	cout << "\n[main] End of main" << endl;

	return 0;
}