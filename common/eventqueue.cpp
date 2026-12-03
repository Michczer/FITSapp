#pragma once
#include "eventqueue.h"

void EventQueue::push(Event e)
{
	std::lock_guard<std::mutex> lock(mtx_);
	events_.push_back(e);
}

std::vector<Event> EventQueue::drain()
{
	std::lock_guard<std::mutex> lock(mtx_);
	std::vector<Event> out;
	out.swap(events_);
	return out;
}
