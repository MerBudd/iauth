// SPDX-License-Identifier: GPL-3.0-or-later
//
// accept() for the loopback daemons' main loops.
//
// iDroid 0.12.0-402 and -403 implement a cancelable accept() with a Linux system call that
// Android's app seccomp filter rejects, so the daemon is killed (SIGSYS) at its first accept()
// and launchd restarts it forever (fixed in tiann/iDroid#5392). accept$NOCANCEL, the variant
// libsystem exports for code that is not a pthread cancellation point, never takes that path,
// and iDroid treats both alike in every other version. These loops are never canceled with
// pthread_cancel(), so nothing is lost by using it everywhere.
#pragma once

#include <dlfcn.h>
#include <sys/socket.h>

inline int daemon_accept(int srv) {
  using AcceptFn = int (*)(int, struct sockaddr*, socklen_t*);
  // Looked up at run time: the symbol is not declared in the SDK's headers, and a system
  // without it still gets the ordinary accept().
  static const AcceptFn nocancel =
      reinterpret_cast<AcceptFn>(dlsym(RTLD_DEFAULT, "accept$NOCANCEL"));
  return nocancel ? nocancel(srv, nullptr, nullptr) : accept(srv, nullptr, nullptr);
}
