#include "Thread.h"
#include "ThreadController.h"

ThreadController::ThreadController(unsigned long _interval): Thread(){
	cached_size = 0;
	clear();
	setInterval(_interval);
	#ifdef USE_THREAD_NAMES
		ThreadName = "ThreadController ";
		ThreadName = ThreadName + ThreadID;
	#endif
}

void ThreadController::run(){
	if(_onRun != NULL)
		_onRun();
	unsigned long time = millis();
	int checks = 0;
	for(int i = 0; i < MAX_THREADS && checks <= cached_size; i++){
		if(thread[i]){
			checks++;
			if(thread[i]->shouldRun(time)){
				thread[i]->run();
			}
		}
	}
	runned();
}

bool ThreadController::add(Thread* _thread){
	for(int i = 0; i < MAX_THREADS; i++){
		if(thread[i] != NULL && thread[i]->ThreadID == _thread->ThreadID)
			return true;
	}
	for(int i = 0; i < MAX_THREADS; i++){
		if(!thread[i]){
			thread[i] = _thread;
			cached_size++;
			return true;
		}
	}
	return false;
}

void ThreadController::remove(int id){
	for(int i = 0; i < MAX_THREADS; i++){
		if(thread[i]->ThreadID == id){
			thread[i] = NULL;
			cached_size--;
			return;
		}
	}
}

void ThreadController::remove(Thread* _thread){
	remove(_thread->ThreadID);
}

void ThreadController::clear(){
	for(int i = 0; i < MAX_THREADS; i++){
		thread[i] = NULL;
	}
	cached_size = 0;
}

int ThreadController::size(bool cached){
	if(cached)
		return cached_size;
	int size = 0;
	for(int i = 0; i < MAX_THREADS; i++){
		if(thread[i])
			size++;
	}
	cached_size = size;
	return cached_size;
}

Thread* ThreadController::get(int index){
	int pos = -1;
	for(int i = 0; i < MAX_THREADS; i++){
		if(thread[i] != NULL){
			pos++;
			if(pos == index)
				return thread[i];
		}
	}
	return NULL;
}

long ThreadController::runOrDelay(){
	unsigned long now = millis();
	// Run all threads that are due
	for(int i = 0; i < MAX_THREADS; i++){
		if(thread[i] && thread[i]->enabled && thread[i]->shouldRun(now)){
			thread[i]->run();
		}
	}
	// Find minimum delay until next thread run
	now = millis();
	long minDelay = 100; // default 100ms if no threads found
	bool found = false;
	for(int i = 0; i < MAX_THREADS; i++){
		if(thread[i] && thread[i]->enabled){
			long delay = (long)(thread[i]->getNextRunTime() - now);
			if(!found || delay < minDelay){
				minDelay = delay;
				found = true;
			}
		}
	}
	if(minDelay < 0) minDelay = 0;
	return minDelay;
}
