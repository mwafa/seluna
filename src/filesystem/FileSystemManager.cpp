#include "filesystem/FileSystemManager.h"

bool FileSystemManager::initialized = false;

bool FileSystemManager::init(bool formatOnFail)
{
  if (initialized)
  {
    Serial.println("SPIFFS already initialized");
    return true;
  }

  if (!SPIFFS.begin(formatOnFail))
  {
    Serial.println("SPIFFS mount failed");
    return false;
  }

  initialized = true;
  Serial.println("SPIFFS mounted successfully");

  // Print file system info
  Serial.printf("Total space: %d bytes\n", SPIFFS.totalBytes());
  Serial.printf("Used space: %d bytes\n", SPIFFS.usedBytes());

  return true;
}

bool FileSystemManager::fileExists(const char *path)
{
  return SPIFFS.exists(path);
}

String FileSystemManager::readFile(const char *path)
{
  if (!fileExists(path))
  {
    Serial.printf("File not found: %s\n", path);
    return "";
  }

  File file = SPIFFS.open(path, "r");
  if (!file)
  {
    Serial.printf("Failed to open file: %s\n", path);
    return "";
  }

  String content = "";
  while (file.available())
  {
    content += (char)file.read();
  }
  file.close();

  return content;
}

bool FileSystemManager::writeFile(const char *path, const String &content)
{
  File file = SPIFFS.open(path, "w");
  if (!file)
  {
    Serial.printf("Failed to create file: %s\n", path);
    return false;
  }

  size_t written = file.print(content);
  file.close();

  return written == content.length();
}

void FileSystemManager::listFiles(const char *dirPath)
{
  File root = SPIFFS.open(dirPath);
  if (!root || !root.isDirectory())
  {
    Serial.println("Failed to open directory");
    return;
  }

  Serial.printf("\nFiles in %s:\n", dirPath);
  File file = root.openNextFile();
  while (file)
  {
    Serial.printf("  %s (%d bytes)\n", file.name(), file.size());
    file = root.openNextFile();
  }
  Serial.println();
}
