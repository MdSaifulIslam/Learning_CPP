#include <iostream>
//#include <generator>
#include <coroutine>

using namespace std;

//generator<int> CoNumbers(int start, int end, int step = 1) {
//	for (int i = start; i < end; i += step) co_yield i;
//}

class Task {
public:
	struct promise_type
	{
		Task get_return_object() {
			cout << __func__ << endl;
			auto handle = coroutine_handle<promise_type>::from_promise(*this);
			return { handle };
		}
		suspend_always initial_suspend() {
			cout << __func__ << endl;
			return {};
		}
		suspend_always final_suspend()noexcept {
			cout << __func__ << endl;
			return {};
		}
		void unhandled_exception() {
			cout << __func__ << endl;
			terminate();
		}
		void return_void() {
			cout << __func__ << endl;
		}
	};
	Task(const coroutine_handle<promise_type>& handle) : m_Handle{handle} {
		cout << __func__ << endl;
	}
	void Resume() {
		if (m_Handle) {
			m_Handle.resume();
		}
	}
private:
	coroutine_handle<promise_type> m_Handle{};
};

Task CoFunction() {
	cout << __func__ << endl;
	co_return;
}

int main() {

	cout << __func__ << endl;
	auto task = CoFunction();
	task.Resume();

	return 0;
}