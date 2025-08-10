
# Parallel Processe

This is a program to process the file bigdata.txt and determine how many times the following words appear, regardless of the case: the, of, and, a, to in the data file.

A basic approach would be to write a program that sequentially scans the entire file and counts each word's occurrences. However, a more efficient method involves parallel processing using multiple processes.
## Features

- Parallel Processing
- Uses fork system call to create multiple child processes.
- Used read, write system call to read text file
- Assigning task to each child process.
- Combining the result of each child process.
- Take number of processes as input
- Print time taken to complete the complete task. 
## Tech Stack

**C**: The core language used to create the program.

## Run Locally

Clone the project

```bash
git clone https://github.com/menishantsharma/Parallel-Processed-Word-Counter
```

Go to the project directory

```bash
cd Parallel-Processed-Word-Counter
```

Compiler the program

```bash
gcc wordCounter.c -o wordCounter
```

Run the program

```bash
./wordCounter <number_of_process>
```
## Screenshots

![Example](assets/result.png)
## Authors

- **Nishant Sharma** - MTech CSE Student at IIT Bombay
- **Github** - [@Nishant Sharma](https://github.com/menishantsharma)


## License

[MIT](https://choosealicense.com/licenses/mit/)

