# cns

`cns` is a small transpiler written in C++ for experimenting with a C-like language that supports namespaces. It reads a `.cns` source file, tokenizes and parses it, then writes the generated C code to a `.C` file next to the source file.

Main goal was to have C with namespaces. 

## How it works

The compiler currently handles a small subset of the language. It turns namespace declarations into name prefixes on generated functions and variables. For example, `Math::add` becomes `cns_Math__add` in the generated output. Qualified names in expressions are mangled the same way.

For example, `test.cns` contains:

```c
namespace Math {

    int add(int a, int b);

    int multiply(int a, int b) {
        return a * b;
    }

}

int main() {
    return Math::add(10, 20);
}
```

Running `./build/cns test.cns` prints the tokens and AST, then writes this generated code to `test.C`:

```c
int cns_Math__add(int a, int b);
int cns_Math__multiply(int a, int b) {
    return (a * b);
}

int main(void) {
    return cns_Math__add(10, 20);
}
```

## How to use

Build with CMake:

```sh
cmake -S . -B build
cmake --build build
```

Run it with a `.cns` file:

```sh
./build/cns test.cns
# Writes generated C code to test.C
```

The program prints tokens, a parse summary and AST, and reports the output file path. The `.C` output uses the same basename and directory as the input file. See [`test.cns`](test.cns) for a small example.

## TODO

- [ ] Add Type Safety
