#include <iostream>
#include <thread>
#include <future>

using namespace std;

int Downlader(int count) {
	int sum{};
	for (int i = 0; i < count; i++) {
		cout << '.';
		this_thread::sleep_for(chrono::milliseconds(300));
		sum += i;
	}
	cout << endl;
	return sum;
}

int main() {

	future<int> result = async(launch::deferred, Downlader, 10);
	this_thread::sleep_for(chrono::seconds(1));

	cout << "\nmain() thread continoues execution ..." << endl;
	
	if (result.valid()) {

		//auto status = result.wait_for(chrono::seconds(4));
		auto timepoint = chrono::steady_clock::now();
		timepoint += chrono::seconds(1);
		auto status = result.wait_until(timepoint);

		switch (status) {
		case future_status::deferred:
			cout << "Task is synchronous" << endl;
			break;
		case future_status::ready:
			cout << "Result is Ready" << endl;
			break;
		case future_status::timeout:
			cout << "Timeout: still running" << endl;
			break;
		}

		auto sum = result.get();
		cout << sum << endl;
	}

	return 0;
}