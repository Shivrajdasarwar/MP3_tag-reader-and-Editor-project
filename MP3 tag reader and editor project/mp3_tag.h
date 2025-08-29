/* Name: Dasarwar Shivraj
   Project: mp3 tag reader and editor
   Date: 07/08/2025
*/

#ifndef MP3_TAG_H
#define MP3_TAG_H

#include <stdlib.h>
#include <stdio.h>  // 📄 Required for FILE pointer

// 🎧 ======================= STRUCTURE DEFINITION ========================= 🎧

// 📂 Structure to hold all necessary file information for viewing/editing tags
typedef struct 
{
    FILE *file_ptr;           // 📁 Pointer to original MP3 file
    char *file_name;          // 🏷️ Original file name
    
    FILE *new_file_ptr;       // 📁 Pointer to new file (for editing)
    char *new_file_name;      // 🏷️ New edited file name

    int tag_index;            // 🔢 Index of tag to be edited
    char new_value[50];       // 📝 New value to write into tag
} Mp3FileInfo;

// ✅ ======================== ENUM DEFINITIONS =========================== ✅

// 🔁 Status codes
typedef enum
{
    success,
    failure
} Status;

// ⚙️ Operation types
typedef enum
{
    Operation_View,
    Operation_Edit,
    Operation_Help,
    Operation_Invalid
} OperationType;

// 🔍 ======================= FUNCTION PROTOTYPES ========================= 🔍

// 🧠 Determine the operation type based on CLI arguments
OperationType check_operation(char *argv[]);

// 📂 Read & validate arguments for viewing MP3 tags
Status read_and_validate_view_args(char *argv[], Mp3FileInfo *mp3);

// 👁️ Display the MP3 tag contents
Status view_the_mp3_file(Mp3FileInfo *mp3);

// 📂 Open MP3 file in read mode
Status open_file(Mp3FileInfo *mp3);

// 📂 Open files needed for editing
Status open_file_for_edit(Mp3FileInfo *mp3);

// ⏭️ Skip the 10-byte ID3v2 header
Status skip_header(FILE *fptr);

// 🏷️ Retrieve the desired tag ID to edit
Status get_the_tag_id(Mp3FileInfo *mp3, char *tag);

// 🔢 Retrieve tag size from frame
int get_size(Mp3FileInfo *mp3);

// ⏩ Skip unwanted bytes (e.g., frame flags)
Status skip_the_bytes(FILE *fptr);

// 📥 Extract data of given size from the file
void get_data(Mp3FileInfo *mp3, char *data, int size);

// 🔎 Identify tag and display its content
void check_and_display_tag(char *tag, char *data);

// 🛠️ Validate arguments before editing
Status read_and_validate_edit_args(char *argv[], Mp3FileInfo *mp3);

// 📘 Display usage/help information
void display_help_menu();

// 🔁 Convert 4-byte sync-safe big-endian to integer
unsigned int big_endian_to_little_endian(unsigned char *size_bytes);

// ✂️ Copy beginning portion of MP3 file before editing tag
Status copy_first_part(Mp3FileInfo *mp3);

// 🖋️ Modify the tag in the new file
Status edit_tag(Mp3FileInfo *mp3);

// 📥 Copy the remaining part of MP3 file after editing
Status copy_remaining(Mp3FileInfo *mp3);

#endif
