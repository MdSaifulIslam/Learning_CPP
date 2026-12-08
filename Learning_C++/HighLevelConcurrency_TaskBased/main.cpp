#include <iostream>
#include <thread>
#include <future>

using namespace std;

int Downlader(promise<int> &data) {
	auto f = data.get_future();
	try
	{
		cout << "[Task] Waiting for the count value ..." << endl;
		auto count = f.get();
		cout << "[Task] count acquired !!!" << endl;

		int sum{};
		for (int i = 0; i < count; i++) {
			cout << '.';
			this_thread::sleep_for(chrono::milliseconds(200));
			sum += i;
		}
		throw runtime_error{ "[Task] Total sum collection error." };
		cout << endl;
		return sum;
	}
	catch (const std::exception& ex)
	{
		cout << "[Task] Exception: " << ex.what() << endl;
	}
}

int main() {

	promise<int> data;

	future<int> result = async(launch::async, Downlader, ref(data));
	this_thread::sleep_for(chrono::seconds(4));

	try
	{
		cout << endl << "[main] Setting the data in promise!" << endl;
		//throw runtime_error{ "[main] Data is not available ...!" };
		data.set_value(10);

		if (result.valid()) {

			auto sum = result.get();
			cout << sum << endl;
		}
	}
	catch (const std::exception& ex)
	{
		//data.set_exception(make_exception_ptr(ex));
		cout << "[main] the error is: " << ex.what() << endl;
	}

	return 0;
}