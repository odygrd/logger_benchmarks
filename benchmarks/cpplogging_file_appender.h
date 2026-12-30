#pragma once

#include "filesystem/file.h"
#include "logging/appender.h"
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

/**
 * Hands each message to the kernel at once, for the synchronous benchmarks. FileAppender can flush after each message,
 * but then it also calls fsync().
 */
class UnbufferedFileAppender final : public CppLogging::Appender
{
public:
  explicit UnbufferedFileAppender(CppCommon::Path const& path) : _file(path)
  {
    constexpr size_t buffer_size = 0;
    _file.Create(false, true, CppCommon::File::DEFAULT_ATTRIBUTES, CppCommon::File::DEFAULT_PERMISSIONS, buffer_size);
  }

  // As in FileAppender, the last byte of the record is not part of the message
  void AppendRecord(CppLogging::Record& record) override { _file.Write(record.raw.data(), record.raw.size() - 1); }

private:
  CppCommon::File _file;
};
