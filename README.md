<div id="top">

<!-- HEADER STYLE: CLASSIC -->
<div align="center">

# UQSYNONYM

<em>Search Smarter, Write Better, Explore Every Word</em>

<!-- BADGES -->
<img src="https://img.shields.io/github/last-commit/yourusername/uqsynonym?style=flat&logo=git&logoColor=white&color=0080ff" alt="last-commit">
<img src="https://img.shields.io/github/languages/top/yourusername/uqsynonym?style=flat&color=0080ff" alt="repo-top-language">
<img src="https://img.shields.io/github/languages/count/yourusername/uqsynonym?style=flat&color=0080ff" alt="repo-language-count">

<em>Built with the tools and technologies:</em>

<img src="https://img.shields.io/badge/C-A8B9CC.svg?style=flat&logo=C&logoColor=black" alt="C">

</div>
<br>

---

## Table of Contents

- [Overview](#overview)
- [Getting Started](#getting-started)
    - [Prerequisites](#prerequisites)
    - [Installation](#installation)
    - [Usage](#usage)

---

## Overview

`uqsynonym` is a powerful Command Line Interface (CLI) program written in C that functions as a sophisticated synonym search engine. By reading a standard thesaurus dictionary file, the program identifies and retrieves related words based on specific user queries. It goes beyond simple lookups by supporting length constraints, wildcard pattern matching, and flexible input modes (both direct arguments and interactive standard input), making it an excellent tool for word games, writing, and linguistic exploration.

**Why uqsynonym?**

This project demonstrates low-level C programming expertise with features including:

- 💻 **Interactive & CLI Mode:** Accepts queries directly from terminal arguments or runs in an interactive mode by reading from standard input (`stdin`).
- 📏 **Length Constraints (`#`):** Supports searching for synonyms with a specific character length. (e.g., `word#5` finds synonyms of "word" that are exactly 5 letters long).
- 🔍 **Pattern Matching (`/`):** Utilizes wildcard searches for precise matching. (e.g., `word/s..rt` finds synonyms that match the provided dot-notation pattern).
- 🔤 **Alphabetical Sorting (`--order`):** Features an optional flag to sort search results alphabetically for better readability.
- 🧠 **Dynamic Memory Management:** Intensive use of `malloc`, `realloc`, and `free` to safely manage 2D/3D string arrays without buffer overflows or memory leaks.
- ⚙️ **Function Pointers & `qsort()`:** Implementation of custom comparator functions utilizing C's built-in `qsort()` for efficient data sorting.

---

## Getting Started

### Prerequisites

This project requires the following dependencies:

- **Programming Language:** C
- **Compiler:** GCC (GNU Compiler Collection) or any standard C compiler
- **Build Tool:** Make

### Installation

1. **Clone the repository:**

    ```sh
    ❯ git clone https://github.com/yourusername/uqsynonym.git
    ```

2. **Navigate to the project directory:**

    ```sh
    ❯ cd uqsynonym
    ```

3. **Compile the program:**

    ```sh
    ❯ make
    ```

### Usage

The basic syntax for running the program is:

```sh
❯ ./uqsynonym [--order] [--synfile filename] [queries...]
```

**Examples:**

**Search with a length constraint** — Find synonyms of `happy` that are exactly 3 letters long:

```sh
❯ ./uqsynonym --synfile thesaurus.txt happy#3
```

**Search with a wildcard pattern** — Find synonyms of `fast` that match a specific letter pattern:

```sh
❯ ./uqsynonym --synfile thesaurus.txt fast/q...k
```

**Interactive Mode with sorting** — Launch the program to continuously accept queries via `stdin`, sorting outputs alphabetically:

```sh
❯ ./uqsynonym --order --synfile thesaurus.txt
```

---

<div align="left"><a href="#top">⬆ Return</a></div>

---