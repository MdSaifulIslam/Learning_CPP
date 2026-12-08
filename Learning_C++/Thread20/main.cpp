#include <iostream>
#include <thread>
#include <string>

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

int main() {
	jthread task{ Task };
	cout << "Thread started." << endl;
	cout << "Press enter to stop." << endl;

	cin.get();
	task.request_stop();

	cout << "main stopped" << endl;
	//task.join();
}