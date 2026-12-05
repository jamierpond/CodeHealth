## codehealth: checks your change didn't make the code harder to maintain

`codehealth` scores how maintainable each source file in a git repository is,
from 1 to 10, and names the functions that pull the score down: too complex,
too long, too deeply nested, too many arguments, duplicated. It reads C, C++,
Objective-C, Objective-C++, Python, TypeScript and JavaScript.

### Before you show a diff, report work done, or open a pull request

Run this in the repository:

```sh
codehealth diff --check
```

The base is origin's default branch (else `HEAD`); `codehealth diff develop`
compares with another. Uncommitted and untracked files count. For each changed
file it prints the score before and after, and the findings introduced, made
worse and fixed, by function and line:

```
1 changed source files since origin/main (7abe2a6eca)

Degraded
   7.25 ->  6.85  -0.40  M Source/Main.cpp
      new Complex Method: isOnlyPrintingHelpVersionOrDocs line 533 (0 -> 9)
      worse Large Method: runCommand line 269 (86 -> 88)

codehealth: 1 new finding(s) in changed files, first: Complex Method in isOnlyPrintingHelpVersionOrDocs at Source/Main.cpp:533
```

It exits 1 if a changed file's score dropped or gained a finding; the last
line, on stderr, says which. Fix those first, or say why one stays. Put the
before and after scores of the changed files in your report. `--json` prints
the whole report for scripts.

### Looking around a repository

- `codehealth health --top 5` lists the worst files and their findings.
- `codehealth hotspots` lists files that change often and are complex.
- `codehealth coupling` lists files that usually change together.
- `codehealth duplicates` numbers the duplicated functions; `codehealth dup 1`
  prints pair 1 side by side.
- `codehealth path/to/repo --check 9` exits 1 if any file scores below 9,
  printing each one to stderr.

<<<<<<< Updated upstream
`--extensions` (short form `-e`) followed by one or more extensions, on the
full report, `diff` and every section, analyses only files with those
extensions and skips every other file as if codehealth could not read it:
`codehealth diff develop --extensions cpp h`, or `codehealth diff develop -e cpp h`.

A directory inside a repository works too: only the files under it are
analysed. The full report takes it as a bare argument (`codehealth lib/thing`)
and each section as `--dir <directory>` (default: the working directory). Any
=======
Each section and `diff` take `--repository <dir>` (default: the working
directory); a folder inside the repository limits the report to the files
under it, as `codehealth path/to/repo/lib` does. Any
>>>>>>> Stashed changes
unambiguous prefix of a subcommand works (`dup`); an ambiguous one (`d`)
lists what it could mean. `codehealth <subcommand> --help` shows every option.

### Exit codes

0 when the check passes. 1 when `--check` fails, a prefix is ambiguous, or a
duplicated pair number does not exist. 2 for arguments that do not parse.
`codehealth docs` prints this text; `codehealth help` lists the options.
