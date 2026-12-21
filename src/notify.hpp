#pragma once

#include <string>

// Shows a desktop notification through notify-send, if it's installed. Doesn't
// wait for it, so the interface never stalls.
void notify(const std::string& title, const std::string& body);

// Cleans up after notify-send processes that have finished. Call regularly.
void reapNotifications();
