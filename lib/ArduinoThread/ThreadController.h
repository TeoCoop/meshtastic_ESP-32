#ifndef ThreadController_h
#define ThreadController_h

#include "Thread.h"
#include "inttypes.h"

#define MAX_THREADS 32

class ThreadController: public Thread{
protected:
	Thread* thread[MAX_THREADS];
	int cached_size;
public:
	ThreadController(unsigned long _interval = 0);

	void run();
	bool add(Thread* _thread);
	void remove(int _id);
	void remove(Thread* _thread);
	void clear();
	int size(bool cached = true);
	Thread* get(int index);

	// Meshtastic extension: run due threads and return ms until next run
	long runOrDelay();
};

#endif
