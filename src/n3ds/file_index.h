#ifndef N3DS_FILE_INDEX_H
#define N3DS_FILE_INDEX_H

/* Which files there are, from memory. The game asks for thousands of files that do not exist: each picture and each letter
 * of a font by four names. On the SD card each such question takes a few milliseconds. A folder is read once, the first time
 * that something in it is wanted. Only for the main thread. */

/* Zero when there is certainly no file or folder of this name, in any letter case. Nonzero when there is, or may be. */
int FileIndex_MayExist(const char* path);

/* The program has made this file. */
void FileIndex_Add(const char* path);

/* Forgets everything: a folder is new, or files have moved. */
void FileIndex_Forget(void);

#endif
