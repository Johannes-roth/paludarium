// Test doubles for FW-S25 (logic/mcp23017_supervisor.h): freeing the bus,
// switching off and the note in the flash. Each records the order in which it
// was called, in one shared list.
#pragma once

#include <string>
#include <vector>

#include "logic/mcp23017_supervisor.h"

struct CallLog {
  std::vector<std::string> calls;
};

class TestBusRecovery final : public logic::mcp23017::BusRecovery {
 public:
  explicit TestBusRecovery(CallLog& log) : log_(log) {}
  bool free_bus() override {
    log_.calls.push_back("free_bus");
    ++count;
    return works;
  }
  int count = 0;
  bool works = true;

 private:
  CallLog& log_;
};

class TestShutdown final : public logic::mcp23017::Shutdown {
 public:
  explicit TestShutdown(CallLog& log) : log_(log) {}
  void main_switch_off() override {
    log_.calls.push_back("main_switch_off");
    ++main_switch;
  }
  void ato_and_fertilizer_off() override {
    log_.calls.push_back("ato_and_fertilizer_off");
    ++ato_and_fertilizer;
  }
  int main_switch = 0;
  int ato_and_fertilizer = 0;

 private:
  CallLog& log_;
};

class TestNote final : public logic::mcp23017::RestartNote {
 public:
  explicit TestNote(CallLog& log) : log_(log) {}
  bool write() override {
    log_.calls.push_back("note");
    ++written;
    return works;
  }
  int written = 0;
  bool works = true;

 private:
  CallLog& log_;
};
