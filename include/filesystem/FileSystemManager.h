#ifndef FILESYSTEM_MANAGER_H
#define FILESYSTEM_MANAGER_H

#include <Arduino.h>
#include "SPIFFS.h"

class FileSystemManager
{
public:
  static bool init(bool formatOnFail = true);
  static bool fileExists(const char *path);
  static String readFile(const char *path);
  static bool writeFile(const char *path, const String &content);
  static void listFiles(const char *dirPath = "/");

private:
  static bool initialized;
};

#endif // FILESYSTEM_MANAGER_H
