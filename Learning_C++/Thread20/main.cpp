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

void Task() { DoTask(5, "Work"); };

int main() {
	jthread task{ Task };
	cout << "Thread started." << endl;
	//task.join();
}