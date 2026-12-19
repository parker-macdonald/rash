# rash User Guide

This guide, while not super in depth, shows you how to use rash, and some of it's differences compared to other shells.

# Operating Modes

rash has different operating modes based off the parameters you run it with.

## Interactive Mode

When you run rash with no arguments, you enter interactive mode.

You can type out commands and run them just as with other shells.

### Prompts

Like most shells you can set a custom prompt, but in rash this is accomplished using the `config` builtin along with a shell expression.

For example:

```console
$ config set interactive.prompt 'LOGIN + "<- thats me "' // sets prompt to username <- thats me
```

There's a bunch of builtin variables you can use for different things, a few include:

- `LAST_STATUS`: status of the last command to run
- `HOSTNAME`: system hostname
- `PWD`: current working directory
- `PPWD`: short for pretty print working directory, this variable is equivalent to `PWD` except that `$HOME` is replaced by a tilde (~)

You can view the whole list of available variables with the `var` command.

A common prompt might be:

``` console
$ config set interactive.prompt 'LOGIN + "@" + HOSTNAME + ":" + PPWD + (EUID == 0 ? "#" : "$") + " "'
```

This prompt is: `user@host:/working/dir$ ` or `root@host:/working/dir# ` if the user is root.

### .rashrc file

If you have a `.rashrc` file in the root of your HOME folder, it will get executed when you start up rash in interactive mode (and no other mode!).

For example:

```console
$ cat ~/.rashrc
config set interactive.prompt 'LOGIN + "@" + HOSTNAME + ":" + PPWD + (EUID == 0 ? "#" : "$") + " "'
$ rash
user@hostname:~$ 
```

## Scripting Mode

When you run rash with one argument, you enter scripting mode, which is used to run commands from files.

While rash is not designed to be used for shell scripting, you still can run commands inside files.

For example:

```console
$ cat example.rash
setvar a hello
setvar b world

echo {a} {b} // prints hello world
$ rash example.rash
hello world
```

Most shell scripting functionality, such as loops, if blocks, and case statements is not present in rash. While they might be added in the future, I wouldn't get my hopes up.

It's also worth noting, that unlike other shells, pressing Ctrl+C while executing a shell script will exit out of the entire shell script, not just the current command.

## One-Shot Mode

When you run rash with the `-c` option, rash is run in one-shot mode. This is used to run a single command then exit.

For example:

```console
$ rash -c "echo hello world!"
hello world!
```

You can also can use a semicolon to run multiple commands, for example:

```console
$ rash -c "setvar a 'hello world!'; echo {a}"
hello world!
```

# Features

## Shell Variables

In rash, shell variables have types (unlike in most other shells where they are all strings).

Below is a list of all the possible types a shell variable can be:

- string
- number (double precision float)
- boolean
- null

To declare a shell variable, you use the `setvar` command. This command uses type inference by default, but you can override this with the `-t` option.

For example:

```sh
// with type inference
setvar my_str hello
setvar my_num 67
setvar my_bool true
setvar my_null null

// without type inference
setvar my_str -t string 67
setvar my_num -t number 420
setvar my_bool -t boolean false
setvar my_null -t null null
```

Declaring a variable without type inference is really only for strings. If you wanted to have a string with the contents "null" for example `setvar my_str null` will make the type of `my_str` `null`, so you must do `setvar my_str -t string null` instead. 

To retrieve the contents of your shell variables you use a *shell expression*.

A shell expression is sort of like a calculator or a minimal programming language. It's kinda like Python or bc.

To use shell expressions you surround them with braces {}, and the evaluated contents will be evaluated into a string and added as an argument.

An example:

```sh
setvar num_1 32
setvar num_2 35

echo {num_1} // prints 32
echo {num_1 + num_2} // prints 67
```

### Shell Variables: Operators

For binary operators, assume the first term of the equation is $a$ and the second term is $b$.

Let $str(x)$ convert $x$ into a string.

| Operator | Type Signature              | Output |
|----------|-----------------------------|--------|
| +        | string + any -> string      | $a$ concatenated with $str(b)$ |
|          | any + string -> string      | $str(a)$ contatenated with $b$ |
|          | number + number -> number   | $a + b$ |
| -        | number - number -> number   | $a - b$ |
| *        | number * number -> number   | $a \times b$ |
| /        | number / number -> number   | $a \div b$ |
| %        | number % number -> number   | $a \mod b$ |
| **       | number ** number -> number  | $a ^ b$ |
| ==       | any == any -> boolean       | true iff $a$ and $b$ share the same type and value |
| !=       | any != any -> boolean       | false iff $a$ and $b$ share the same type and value |
| >        | number > number -> boolean  | $a \gt b$ |
| <        | number < number -> boolean  | $a \lt b$ |
| >=       | number >= number -> boolean | $a \ge b$ |
| <=       | number <= number -> boolean | $a \le b$ |
| !        | !boolean -> boolean         | $\neg a$ |
| +        | +number -> number           | $a$ (unary plus, the identity function, leaves number as it was.) |
| -        | -number -> number           | $-a$ (unary minus, negate (or multiply by -1) the number.) |

To unset a shell variable, you use the `unsetvar` command, and you can list all declared shell variables with the `var` command.

For example:

```console
$ setvar key value
$ setvar key2 value2
$ var
{key}:  "value" (type: string)
{key2}: "value2" (type: string)
{LAST_STATUS}:  0 (type: number)
$ unsetvar key
$ var
{key2}: "value2" (type: string)
{LAST_STATUS}:  0 (type: number)
```

You might be wondering what `LAST_STATUS` is doing in the list of shell variables. It contains the exit code of the last program to run. (For pipelines this is the exit code of the last program in the pipeline).

For example:

```console
$ rash -c "exit 69" // use one-shot mode to run a process with an exit code of 69
$ echo {LAST_STATUS}
69
$ false
$ echo {LAST_STATUS}
1
$ true
$ echo {LAST_STATUS}
0
$ true | true | false // this is a pipeline
$ echo {LAST_STATUS}
1
```

## Environment Variables

Environment variables are retrived with `$` syntax (just like in bash), and can be declared using the `setenv` or `export` commands.

```bash
setenv A hello
// or
export B=world

echo $A $B // prints hello world
echo ${A} ${B} // also prints hello world
```

The reason you might want to putt braces around the name of the variable is so that you can access variables that have more than just letters, numbers, and underscores in the name.

```bash
setenv 'what!?' value
echo $what!? // rash: environment variable ‘what’ does not exist.
echo ${what!?} // value
```

### Subshells

You can run commands inside of another other commands using something called subshells.

For example, lets say you want to print the users name inside of an echo command.

```bash
echo i am $(whoami), thanks for asking
```

The result of `whoami` gets set as the third argument to echo, so if `whoami` prints `root`, `i am root, thanks for asking` ends up getting printed.

Another useful thing you can do with subshells is run a command with a set environment variable without changing environment variables of the current shell.

```bash
echo $(export a=5; echo $a) // 5
echo $a // rash: environment variable ‘a’ does not exist.
```

Another thing worth noting is that control characters get stripped out of the output, so for example:

```bash
echo $(echo -e 'line 1\nline2') // line1line2
```

Since `\n` is a control character, it is not present in the final output.

Another another thing worth noting is that the result of the command in the subshell is only used in one argument, for example:

```bash
echo contents > 'file with space.txt'

cat $(echo 'file with space.txt') // prints: 'contents'
// is equivalent to:
cat 'file with space.txt' // also prints: 'contents'
// and is NOT equivalent to:
cat file with space.txt // cannot find 'file', 'with', or 'space.txt'
```