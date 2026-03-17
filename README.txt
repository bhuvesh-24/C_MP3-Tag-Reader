                                                 MP3 TAG READER


Author : Bhuvesh Bhagwanani
Language : C
Files : main.c, menu.c, mp3.h, view.c, edit.c, sample.mp3

Description :
--------------

This project is a console-based MP3 Tag Reader implemented in C. It allows users
to extract and display metadata (ID3 tags) from MP3 files. The system parses
the binary structure of the audio file to retrieve information such as title,
artist, album, and year.

The program handles:
--------------
    - ID3v1 (Fixed 128-byte block at end of file)
    - ID3v2 (Variable size header at start of file)
    - Frame parsing (TIT2, TPE1, TALB, etc.)

The program uses:
--------------
    - File Pointers (fseek, fread)
    - Binary Data Parsing
    - Bitwise Operations (Size calculation)
    - String Manipulation & Buffering
    - Command Line Arguments (for file input)
    - Modular design (separate parsing and display logic)

Features :
--------------
   1. View Song Title, Artist, and Album info
   2. Display Genre and Release Year
   3. Edit/Modify existing tags (Optional feature)
   4. Support for ID3v1 and ID3v2.3/2.4 versions
   5. Detailed error handling for non-MP3 or corrupt files
   6. Version detection (Checking for 'ID3' or 'TAG' signatures)

How it works :
--------------
• Header Check → Verifies the first 3 bytes for 'ID3' (v2) or last 128 for 'TAG' (v1).
• Size Calculation → Decodes synchsafe integers to determine tag header size.
• Frame Extraction → Navigates through the file to find specific metadata frames.

Sample Flow :
--------------
./mp3reader -v song.mp3 (View tags)
./mp3reader -e -t "New Title" song.mp3 (Edit title)

Compilation :
--------------
gcc main.c reader.c display.c -o mp3reader (OR) gcc *.c

Summary :
--------------
A utility tool demonstrating binary file navigation, metadata structure analysis,
and byte-level data extraction in C.



                                            ===============================
                                                    END OF README
                                            ===============================
