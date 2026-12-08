#include <iostream>
#include <thread>
#include <string>
#include <format>
#include <vector>
#include <latch>

using namespace std;

void DoTask(int duration, string name) {
	for (int i = 0; i < duration; i++) {
		cout << name << " ";
		this_thread::sleep_for(chrono::seconds(1));
	}
}

void Task(stop_token st) { 
	//DoTask(5, "Work"); 

	while (true) {
		cout << ".";
		this_thread::sleep_for(chrono::seconds(1));
		if (st.stop_requested()) {
			cout << "Thread received the stop signle!" << endl;
			return;
		}
	}
};

void Worker(int duration, string name, latch &lt) {
	cout << format("[{} started init ...]", name) << endl;
	DoTask(duration, name);
	cout << format("[{} finished init !!!]", name) << endl;
	//lt.wait();
	lt.arrive_and_wait();
	DoTask(25, format("-{}- ", name));
}

int main() {

	vector<jthread> threads{};
	latch lt{ 4 };
	threads.emplace_back(Worker, 2, "A", ref(lt));
	threads.emplace_back(Worker, 7, "B", ref(lt));
	threads.emplace_back(Worker, 3, "C", ref(lt));
	threads.emplace_back(Worker, 4, "D", ref(lt));

	//cout << "Press enter to signal ." << endl;
	//cin.get();

	//lt.count_down(4);

	//jthread task{ Task };
	//cout << "Thread started." << endl;
	//cout << "Press enter to stop." << endl;

	//cin.get();
	//task.request_stop();

	//cout << "main stopped" << endl;
	//task.join();

	return 0;
}