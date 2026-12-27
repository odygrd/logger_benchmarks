#pragma once

#include "logging/appenders/file_appender.h"

/**
 * CppLogging's asynchronous processors flush their appenders every two seconds, with no setting to
 * change it, and FileAppender::Flush() calls fsync(). The other libraries hand their data to the
 * kernel and never wait for the disk, so this appender skips it. Stopping the processor still
 * writes everything and closes the file.
 */
class NoFsyncFileAppender final : public CppLogging::FileAppender
{
public:
  using FileAppender::FileAppender;
  void Flush() override {}
};
