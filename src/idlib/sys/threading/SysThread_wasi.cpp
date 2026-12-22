// SPDX-License-Identifier: MIT

// Threads on WASI (a Valhalla ROM): a module has one thread, so none ever starts.
// Whoever would have used one runs its work inline: sdThread::Start reports failure and
// IsRunning stays false (the bots: idBotThreadData::RunFrame from the game's own frame).

#include "../../precompiled.h"
#include "SysThread.h"

bool sdSysThread::Create( threadProc_t proc, void* parms, threadHandle_t& handle, threadPriority_e priority, unsigned int stackSize ) {
	memset( &handle.handle, 0, sizeof( handle.handle ) );
	handle.proc = proc;
	handle.parms = parms;
	handle.priority = priority;
	handle.stackSize = stackSize;
	return true;
}

bool sdSysThread::Start( threadHandle_t& ) {
	return false;
}

bool sdSysThread::Suspend( threadHandle_t& ) {
	return false;
}

bool sdSysThread::Resume( threadHandle_t& ) {
	return false;
}

unsigned int sdSysThread::Exit( unsigned int retVal ) {
	return retVal;
}

void sdSysThread::Join( threadHandle_t& ) {
}

void sdSysThread::Destroy( threadHandle_t& ) {
}

void sdSysThread::SetPriority( threadHandle_t& handle, const threadPriority_e priority ) {
	handle.priority = priority;
}

void sdSysThread::SetProcessor( threadHandle_t&, const unsigned int ) {
}

void sdSysThread::SetName( threadHandle_t&, const char* ) {
}
