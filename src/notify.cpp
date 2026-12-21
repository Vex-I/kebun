#include "notify.hpp"

#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>

extern char** environ;

void notify(const std::string& title, const std::string& body) {
    // Its output would end up on top of the interface.
    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);
    for (int fd = 0; fd <= 2; ++fd)
        posix_spawn_file_actions_addopen(&actions, fd, "/dev/null",
                                         fd ? O_WRONLY : O_RDONLY, 0);

    const char* argv[] = {"notify-send", "--app-name=Kebun", title.c_str(),
                          body.c_str(), nullptr};
    pid_t pid;
    // Nothing to do on failure, the terminal beeps anyway.
    posix_spawnp(&pid, "notify-send", &actions, nullptr,
                 const_cast<char* const*>(argv), environ);
    posix_spawn_file_actions_destroy(&actions);
}

void reapNotifications() {
    while (waitpid(-1, nullptr, WNOHANG) > 0) {}
}
