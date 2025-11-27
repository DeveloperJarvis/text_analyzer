# text_analyzer

## Overview

`text_analyzer` is a C-based program designed to count the number of words, characters, and spaces in a given text. The text can be provided either as a string or read from a file. The program also offers an optional feature to count the frequency of each word in the text.

## Features

- **Word Count**: Counts the number of words in the given text.
- **Character Count**: Counts the total number of characters, including spaces and punctuation.
- **Space Count**: Counts the number of space characters in the text.
- **Word Frequency (Optional)**: Counts and displays the frequency of each word (if enabled).
- **File Input**: Reads input text from a file.
- **String Input**: Accepts direct string input from the user.

## Requirements

- A C compiler (e.g., GCC)
- Standard C library for basic I/O operations

## Installation

1. Clone the repository or download the project files to your local machine.

2. Compile the program using a C compiler. For example, using GCC:

   ```bash
   gcc -o text_analyzer text_analyzer.c
   ```

3. The output will be an executable named `text_analyzer`.

## Usage

### Running with String Input:

If you want to input the text directly via the command line, run the following command:

```bash
./text_analyzer "Your text goes here."
```

### Running with File Input:

If you want to analyze a text file, use the following command:

```bash
./text_analyzer textfile.txt
```

Replace `textfile.txt` with the path to your text file.

### Output Format:

After running the program, it will output the following details:

- Number of words
- Number of characters
- Number of spaces

For example:

```bash
Word count: 15
Character count: 75
Space count: 14
```

If word frequency analysis is enabled, it will display a list of words and their respective counts.

### Example (Word Frequency Analysis):

```bash
Word frequencies:
hello: 2
world: 1
this: 1
is: 1
text: 1
```

### Optional Features

1. **Word Frequency Count**: If you wish to enable the word frequency count, modify the source code to include the relevant section, or uncomment the corresponding lines in `main()`:

   ```c
   // HashMap word_frequencies = count_word_frequency(input_text);
   // print_word_frequency(word_frequencies);
   ```

2. **Advanced Text Parsing (Regex)**: Although not implemented by default, the program can be extended with regular expressions for more advanced text tokenization.

## Functionality Overview

1. **Input Handler**:

   - Reads input from a file or a string.
   - For file input, `read_from_file()` reads the contents.
   - For string input, `read_from_string()` reads the user input.

2. **Text Analyzer**:

   - Counts words, characters, and spaces using simple string manipulations.
   - Counts word frequencies (if enabled) using a hashmap or array.

3. **Output**:

   - Displays the word count, character count, space count, and optionally word frequencies.

## Code Structure

- `text_analyzer.c`: The main C file containing the implementation of the text analyzer.

  - **Main function**: Starts the program and orchestrates input handling, text analysis, and output.
  - **Input handler**: Functions to read from either files or user input.
  - **Text analyzer**: Functions to count words, characters, and spaces.
  - **Word frequency counter (optional)**: Hashmap-based function to count word frequencies.
  - **Output handler**: Functions to display results to the user.

## Contributing

Contributions are welcome! If you would like to add new features or improve existing functionality, feel free to open a pull request.

1. Fork the repository.
2. Clone your fork to your local machine.
3. Make changes or add features.
4. Push your changes to your forked repository.
5. Open a pull request from your fork to the original repository.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- This project was inspired by common text analysis tasks, such as word and character counting.
- Contributions from the open-source community are always welcome!

## Troubleshooting

### Q: The program crashes when I try to open a file.

- **A**: Ensure that the file path is correct and that the file is accessible. Make sure you have permission to read the file.

### Q: The word count seems off.

- **A**: Make sure there are no extra spaces, tabs, or special characters in your input. Check if your input text is formatted correctly.

### Q: How do I count word frequencies?

- **A**: To enable word frequency counting, you need to uncomment the lines in the `main()` function that call `count_word_frequency()` and `print_word_frequency()`.

---

This README should help users get started with the `text_analyzer` project and provide an overview of its functionality and setup. Feel free to extend it as you add more features or improvements!

### Install GCC

For Ubuntu:

```bash
sudo apt install gcc -y
```

## Compile using gcc

```bash
gcc -g -Wall -Wextra -o text_analyzer.out text_analyzer.c
# optional: if header is in different directory
gcc -I/path/to/header/files -o text_analyzer.out text_analyzer.c
```

## Execute the object file

1. Simple execute

```bash
./text_analyzer.out
```

## For Windows:

**NOTE** Clang will throw error for fopen is deprecated

### Install clang

1. Install Microsoft Visual Studio
2. Add to your windows path:
3. Win+ R > sysdm.cpl
4. Advanced > Environment Variables
5. System variables > Path > Edit
6. Add (C:\Program Files\Microsoft Visual Studio\18\<Version>\VC\Tools\Llvm\bin
   )

### Compile using clang

```bash
clang -c text_analyzer.c -o text_analyzer.o
clang text_analyzer.o -o text_analyzer_x64.exe
```

### Execute the object file

1. Simple execute

```bash
text_analyzer_x64.exe
```

## Creating tag

```bash
# 1. Check existing tags
git tag
# 2. Create a valid tag
git tag -a v1.0.0 -m "Release version 1.0.0"
# or lightweight tag
git tag v1.0.0
# push tag to remote
git push origin v1.0.0
```
