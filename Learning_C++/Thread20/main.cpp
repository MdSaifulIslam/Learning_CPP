#include <iostream>
#include <thread>
#include <string>
#include <format>
#include <vector>
#include <latch>
#include <barrier>
#include <semaphore>

using namespace std;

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

void DoTask(int duration, string name) {
	for (int i = 0; i < duration; i++) {
		cout << "--" << name << "--";
		this_thread::sleep_for(chrono::seconds(1));
	}
}

constexpr int PHASE = 2;

counting_semaphore sem{ 1 };
void Worker(int duration, string name/*, barrier<void (*)() noexcept>& bar*/) {
	//for (int i = 1; i <= PHASE; i++) {
	    sem.acquire();
		cout << format("\n[{} started init ...]\n", name) << endl;
		DoTask(duration, name);
		cout << format("\n[{} finished init !!!]\n", name) << endl;
		sem.release();
	//	bar.arrive_and_wait();
	//}
	//lt.wait();
	//DoTask(25, format("-{}- ", name));
	cout << format("\n == {} finished its task == \n", name);
}

void OnPhaseCompleted() noexcept {
	static int phase = 1;
	cout << format("\n === Phase {} finished === \n", phase++);
}

int main() {

	vector<jthread> threads{};
	threads.emplace_back(Worker, 2, "A");
	threads.emplace_back(Worker, 7, "B");
	threads.emplace_back(Worker, 3, "C");
	threads.emplace_back(Worker, 4, "D");

	//barrier bar{ 4, OnPhaseCompleted };
	//threads.emplace_back(Worker, 2, "A", ref(bar));
	//threads.emplace_back(Worker, 7, "B", ref(bar));
	//threads.emplace_back(Worker, 3, "C", ref(bar));
	//threads.emplace_back(Worker, 4, "D", ref(bar));

	//time(s)   0    2  3  4      7    9 10 11     14   16 17 18     21
	//	├────┼──┼──┼──────┼────┼──┼──┼──────┼────┼──┼──┼──────┤
	//	A(2 s)   ████░░░░░░░░░░░░░░│████░░░░░░░░░░░░│████░░░░░░░░░░░░│ done
	//	B(7 s)   ██████████████████│████████████████│████████████████│ done
	//	C(3 s)   ██████░░░░░░░░░░░░│██████░░░░░░░░░░│██████░░░░░░░░░░│ done
	//	D(4 s)   ████████░░░░░░░░░░│████████░░░░░░░░│████████░░░░░░░░│ done

	for (auto& t : threads) {
		t.join();
	}

	cout << "============ALL FINISHED============" << endl;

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