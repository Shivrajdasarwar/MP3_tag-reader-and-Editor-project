/* Name: Dasarwar Shivraj
   Project: mp3 tag reader and editor
   Date: 07/08/2025
*/

#include <stdio.h>
#include <string.h>
#include "mp3_tag.h"

/// 🔍 Check the type of operation requested by the user
OperationType check_operation(char *argv[])
{
    if (strcmp(argv[1], "-v") == 0)
    {
        return Operation_View;
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        return Operation_Edit;
    }
    else if (strcmp(argv[1], "--help") == 0)
    {
        return Operation_Help;
    }

    return Operation_Invalid;
}

/// 📁 Validate arguments for view operation
Status read_and_validate_view_args(char *argv[], Mp3FileInfo *mp3)
{
    if (argv[2] == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("❌ Error                         : MP3 file not provided\n");
        printf("📘 Usage                         : ./a.out -v <.mp3 file>\n");
        printf("====================================================================\n");
        return failure;
    }
    else
    {
        char *ptr = strstr(argv[2], ".mp3");

        if (ptr != NULL && strcmp(ptr, ".mp3") == 0)
        {
            mp3->file_name = argv[2];
        }
        else
        {
            printf("\n🚫 ============================ ERROR ============================= 🚫\n");
            printf("❌ Error                         : Invalid file type (Expecting .mp3)\n");
            printf("📘 Usage                         : ./a.out -v <.mp3 file>\n");
            printf("====================================================================\n");
            return failure;
        }
    }

    return success;
}

/// 🛠️ Validate arguments for edit operation
Status read_and_validate_edit_args(char *argv[], Mp3FileInfo *mp3)
{
    printf("\n🔎 Validating tags for edit...\n");

    // ✏️ Check if tag type is given
    if (argv[2] == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("❌ Error                         : Missing tag type and other arguments\n");
        printf("📘 Usage                         : ./a.out -e -t/-a/-A/-m/-y/-c <text> <.mp3 file>\n");
        printf("🆘 Help                          : ./a.out --help\n");
        printf("====================================================================\n");
        return failure;
    }

    // 🏷️ Determine which tag is being edited
    if (strcmp(argv[2], "-t") == 0)
    {
        mp3->tag_index = 0;
    }
    else if (strcmp(argv[2], "-a") == 0)
    {
        mp3->tag_index = 1;
    }
    else if (strcmp(argv[2], "-A") == 0)
    {
        mp3->tag_index = 2;
    }
    else if (strcmp(argv[2], "-y") == 0)
    {
        mp3->tag_index = 3;
    }
    else if (strcmp(argv[2], "-m") == 0)
    {
        mp3->tag_index = 4;
    }
    else if (strcmp(argv[2], "-c") == 0)
    {
        mp3->tag_index = 5;
    }
    else
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("❌ Error                         : Invalid tag option\n");
        printf("📘 Usage                         : ./a.out -e -t/-a/-A/-m/-y/-c <text> <.mp3 file>\n");
        printf("🆘 Help                          : ./a.out --help\n");
        printf("====================================================================\n");
        return failure;
    }

    // 📌 Check if data to edit is given
    if (argv[3] == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("❌ Error                         : No new tag data provided\n");
        printf("📘 Usage                         : ./a.out -e -t/-a/-A/-m/-y/-c <text> <.mp3 file>\n");
        printf("🆘 Help                          : ./a.out --help\n");
        printf("====================================================================\n");
        return failure;
    }

    // ✏️ Validate data based on tag
    if (strlen(argv[3]) == 0)
    {
        printf("⚠️ Warning                      : Empty data string provided\n");
        return failure;
    }

    switch (mp3->tag_index)
    {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
            strcpy(mp3->new_value, argv[3]);
            break;

        case 3:
            // 📆 Year must be exactly 4 digits and all numeric
            if (strlen(argv[3]) != 4 || strspn(argv[3], "0123456789") != 4)
            {
                printf("\n🚫 ============================ ERROR ============================= 🚫\n");
                printf("❌ Error                         : Year must be 4 digits (0-9 only)\n");
                printf("====================================================================\n");
                return failure;
            }
            strcpy(mp3->new_value, argv[3]);
            break;
    }

    // 📁 Validate MP3 file argument
    if (argv[4] == NULL)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("❌ Error                         : MP3 file name missing\n");
        printf("📘 Usage                         : ./a.out -e <changing content> <.mp3 file>\n");
        printf("====================================================================\n");
        return failure;
    }

    char *ptr = strstr(argv[4], ".mp3");
    if (ptr != NULL && strcmp(ptr, ".mp3") == 0)
    {
        mp3->file_name = argv[4];
        printf("✅ Valid MP3 file detected: %s\n", mp3->file_name);
        return success;
    }
    else
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("❌ Error                         : File must have a `.mp3` extension\n");
        printf("====================================================================\n");
        return failure;
    }
}

// 📁 Function: Open the original file and create a new MP3 file for editing
Status open_file_for_edit(Mp3FileInfo *mp3)
{
    // 📤 Open original MP3 file in read mode
    mp3->file_ptr = fopen(mp3->file_name, "r");
    if (mp3->file_ptr == NULL)
    {
        perror("❌ ERROR");
        printf("⚠️ Could not open source file\n");
        return failure;
    }

    // 💾 Create a new file to write the edited content
    mp3->new_file_name = "new.mp3";
    mp3->new_file_ptr = fopen(mp3->new_file_name, "w");

    if (mp3->new_file_ptr == NULL)
    {
        perror("❌ ERROR");
        printf("⚠️ Could not create new file\n");
        fclose(mp3->new_file_ptr);
        return failure;
    }
}


// 📁 Function: Copy the header and all frames up to the tag to be edited
Status copy_first_part(Mp3FileInfo *mp3)
{
    rewind(mp3->file_ptr); // 🔁 Start from beginning

    char buffer[10];
    
    // 📌 Read 10-byte MP3 header
    if (fread(buffer, 10, 1, mp3->file_ptr) != 1)
    {
        printf("⚠️ Header failed to fetch from original file\n");
        return failure;
    }

    // 💾 Write header to new file
    if (fwrite(buffer, 10, 1, mp3->new_file_ptr) != 1)
    {
        printf("⚠️ Header not written successfully to the new file\n");
        return failure;
    }

    // 📊 Print number of tags to be copied
    printf("🔢 Number of tags: %d\n", mp3->tag_index);

    // 🧩 Copy each tag until the target tag for editing
    for (int i = 0; i < mp3->tag_index; i++)
    {
        char tag[4];

        // 📥 Read and write 4-character tag name
        if (fread(tag, 4, 1, mp3->file_ptr) != 1)
        {
            perror("❌ ERROR reading tag:");
            return failure;
        }
        printf("🎵 %.4s : ", tag);
        fwrite(tag, 4, 1, mp3->new_file_ptr);

        // 📏 Read and write 4-byte size of the tag
        unsigned char size_bytes[4];
        if (fread(size_bytes, 4, 1, mp3->file_ptr) != 1)
        {
            perror("❌ ERROR reading size:");
            return failure;
        }
        fwrite(size_bytes, 4, 1, mp3->new_file_ptr);

        // 🔄 Convert size to integer
        unsigned int size = big_endian_to_little_endian(size_bytes);
        printf("📐 size %d\n", size);

        // 🎯 Read and write 2-byte flag
        char flag[2];
        if (fread(flag, 2, 1, mp3->file_ptr) != 1)
        {
            perror("❌ ERROR reading flags:");
            return failure;
        }
        fwrite(flag, 2, 1, mp3->new_file_ptr);

        // 🧠 Allocate memory for frame data
        char *frame_data = malloc(size);
        if (frame_data == NULL)
        {
            perror("❌ Memory allocation failed");
            return failure;
        }

        // 📥 Read frame data
        if (fread(frame_data, size, 1, mp3->file_ptr) != 1)
        {
            perror("❌ ERROR reading frame data:");
            free(frame_data);
            return failure;
        }

        // 💾 Write frame data
        fwrite(frame_data, size, 1, mp3->new_file_ptr);
        free(frame_data);
    }

    // ✏️ Now call function to edit the target tag
    edit_tag(mp3);

    return success;
}


// ✏️ Function: Edit the target tag and write it to the new file
Status edit_tag(Mp3FileInfo *mp3)
{
    char tag[5] = {0}; // 🛡️ Extra byte for null-terminator

    // 📥 Read tag name
    if (fread(tag, 4, 1, mp3->file_ptr) != 1)
    {
        perror("❌ ERROR reading tag:");
        return failure;
    }
    printf("🎯 %.4s : ", tag);
    fwrite(tag, 4, 1, mp3->new_file_ptr);

    // 📏 Read original tag size
    unsigned char size_bytes[4];
    if (fread(size_bytes, 4, 1, mp3->file_ptr) != 1)
    {
        perror("❌ ERROR reading size:");
        return failure;
    }

    unsigned int original_size = big_endian_to_little_endian(size_bytes);
    printf("🧾 Original size: %d\n", original_size);

    // 📥 Read tag flags (3 bytes)
    char flag[3];
    if (fread(flag, 3, 1, mp3->file_ptr) != 1)
    {
        perror("❌ ERROR reading flags:");
        return failure;
    }

    // ✨ Create new size (including encoding byte)
    int new_size = strlen(mp3->new_value) + 1;

    // 🔄 Convert new size to big-endian format
    unsigned char new_size_bytes[4];
    new_size_bytes[0] = (new_size >> 24) & 0xFF;
    new_size_bytes[1] = (new_size >> 16) & 0xFF;
    new_size_bytes[2] = (new_size >> 8) & 0xFF;
    new_size_bytes[3] = new_size & 0xFF;

    // 💾 Write new size
    fwrite(new_size_bytes, 4, 1, mp3->new_file_ptr);

    // 💾 Write original flags
    fwrite(flag, 3, 1, mp3->new_file_ptr);

    // ✍️ Write the new tag value (excluding encoding byte)
    fwrite(mp3->new_value, new_size - 1, 1, mp3->new_file_ptr);

    // ⏩ Skip original data from source file
    fseek(mp3->file_ptr, original_size - 1, SEEK_CUR);

    // 📤 Copy rest of the file
    copy_remaining(mp3);

    return success;
}


// 📤 Function: Copy remaining content of original file to new file
Status copy_remaining(Mp3FileInfo *mp3)
{
    unsigned char ch;

    // 🔁 Read and write one byte at a time
    while (fread(&ch, 1, 1, mp3->file_ptr) == 1)
    {
        if (fwrite(&ch, 1, 1, mp3->new_file_ptr) != 1)
        {
            perror("❌ ERROR writing byte to new file:");
            return failure;
        }
    }

    return success;
}


