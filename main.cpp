#include <iomanip>
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

// Simple metronome that prints a tick message at a fixed tempo (BPM) on a background thread.
//
// How it works at a high level:
// - We convert BPM (beats per minute) to milliseconds per beat.
// - When started, we record the start timestamp and spawn a worker thread.
// - The worker thread computes when each next beat should occur relative to the start time
//   and prints a tick once the current time reaches that scheduled timestamp.
// - Stopping flips a flag and joins the thread to clean up.


void quit() {


}

class Metronome{
private:
    double bpm;                         // Tempo in beats per minute
    double millisecondsPerBeat;         // Length of one beat, in milliseconds (60000 / bpm)
    bool isRunning;                     // Controls the lifetime of the background thread loop
    // double elapsedTime;              // (unused) Time passed since start
    int tickCount;                      // Number of ticks emitted so far
    // double nextTickCount;            // (unused) Placeholder for future scheduling logic

    // Timestamp when playback started.
    // chrono::steady_clock::time_point is a monotonic time point suitable for measuring intervals.
    // Note: You used high_resolution_clock below; both are fine for measuring durations,
    // but steady_clock is preferred for interval timing because it is not affected by system clock changes.
    chrono::steady_clock::time_point startTime;

    thread metronome;                   // The background worker thread

public:
    // Constructor initializes tempo and derived millis-per-beat. Default is 120 BPM.

    Metronome(double bmpValue = 60)
        : bpm(bmpValue), isRunning(false), tickCount(0) {
        millisecondsPerBeat = 60000.0 / bpm; // 60,000 ms per minute / bpm
    }

    // Change the tempo on the fly (does not reschedule already elapsed ticks).
    void setBpm(double newBpm) {
        bpm = newBpm;
        millisecondsPerBeat = 60000.0 / bpm;
    }

    // Start the metronome: reset counters, capture start time, and launch the worker thread.
    void start() {
        isRunning = true;
        tickCount = 0;

        // Capture the starting timestamp. We'll schedule all future ticks relative to this fixed point.
        startTime = std::chrono::high_resolution_clock::now();
        cout << "Metronome is set to " << bpm << " bpm" << endl;

        // Spawn the background worker that runs Metronome::run on this instance.
        metronome = thread(&Metronome::run, this);
    }

    // Stop the metronome and wait for the worker thread to finish.
    void stop() {

        if (!isRunning) return;         // No-op if already stopped
        isRunning = false;              // Signal the background loop to exit

        if (metronome.joinable()) metronome.join(); // Ensure the thread is cleaned up
        cout << "\nSet time for metronome has elapsed";
    }

private:
    // Background loop: emits a tick each time the current time reaches the next scheduled beat.
    void run() {
        // The next target time for a tick. Start with the start time so the first tick is immediate.
        auto nextStartTime = startTime;

        while (isRunning) {
            // Current time (high_resolution_clock is typically an alias for steady on many platforms).
            auto now = std::chrono::high_resolution_clock::now();

            // When we've reached the scheduled time, emit a tick and schedule the next one.
            if (now >= nextStartTime) {
                tickCount++;

                // How many seconds have elapsed since we started?
                auto elapsed = std::chrono::duration<double>(now - startTime).count();
                cout << "Metronome tick count " << tickCount << " Elapsed: " << elapsed << " s" << endl;

                // Compute the exact timestamp of the next tick relative to the original start time.
                // This avoids drift that could accumulate if we added fixed delays each time.
                nextStartTime = startTime + std::chrono::milliseconds(
                        static_cast<int>(tickCount * millisecondsPerBeat)
                );
            }

            // NOTE: This loop busy-waits when we're before the next tick time, consuming CPU.
            // In a production metronome, consider sleeping a short duration, e.g.:
            // std::this_thread::sleep_for(std::chrono::milliseconds(1));
            // or computing a dynamic sleep based on (nextStartTime - now).
        }
    }
};


void easy() {

    Metronome metronome;         // Create a metronome instance
    metronome.setBpm(60);        // Easy: 60 BPM
    int sleep;
    cout << "Metronome should run for: ";
    cin >> sleep;
    cout << endl;
    metronome.start();           // Begin ticking on a background thread

    std::this_thread::sleep_for(std::chrono::seconds(sleep));

    metronome.stop();

}

void medium() {
    Metronome metronome;         // Create a metronome instance
    metronome.setBpm(120);       // Medium: 120 BPM
    int sleep;
    cout << "Metronome should run for: ";
    cin >> sleep;
    cout << endl;
    metronome.start();           // Begin ticking on a background thread

    std::this_thread::sleep_for(std::chrono::seconds(sleep));

    metronome.stop();

}

void hard() {
    Metronome metronome;         // Create a metronome instance
    metronome.setBpm(160);       // Hard: 160 BPM
    int sleep;
    cout << "Metronome should run for: ";
    cin >> sleep;
    cout << endl;
    metronome.start();           // Begin ticking on a background thread

    std::this_thread::sleep_for(std::chrono::seconds(sleep));

    metronome.stop();

}


void menu() {
    cout << "Welcome to BeatGuessr" << endl;
    cout << "Choose difficulty" << endl;
    cout << "1.) Easy " << endl;
    cout << "2.) Medium " << endl;
    cout << "3.) Hard " << endl;
    cout << "4.) Quit" << endl;
    cout << "Enter choice: " ;
    int choice;
    cin >> choice;
    switch (choice) {
        case 1: easy();
            break;
        case 2: medium();
            break;
        case 3: hard();
            break;
        case 4: quit();
            break;
        default:
            cout << "Invalid choice" << endl;
    }
}



int main() {
    menu();
    return 0;
}


/*
 * Lean more towards a game
 * add easy, medium and hard levels randomize the bpm that gets set.
 * 60bpm easy
 * 120bpm medium
 * 160bpm Hard
 * on click from html start the metronome and have the backend blink a LED on the raspberry pi
 */