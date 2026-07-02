#include "Thread.h"

Thread::Thread(void (*callback)(void), unsigned long _interval){
	enabled = true;
	canSleep = true;
	onRun(callback);
	_cached_next_run = 0;
	last_run = millis();
	ThreadID = (int)this;
	#ifdef USE_THREAD_NAMES
		ThreadName = "Thread ";
		ThreadName = ThreadName + ThreadID;
	#endif
	setInterval(_interval);
}

void Thread::runned(unsigned long time){
	last_run = time;
	_cached_next_run = last_run + interval;
}

void Thread::setInterval(unsigned long _interval){
	interval = _interval;
	_cached_next_run = last_run + interval;
}

bool Thread::shouldRun(unsigned long time){
	bool time_remaining = (time - _cached_next_run) & 0x80000000;
	return !time_remaining && enabled;
}

void Thread::onRun(void (*callback)(void)){
	_onRun = callback;
}

void Thread::run(){
	if(_onRun != NULL)
		_onRun();
	runned();
}
