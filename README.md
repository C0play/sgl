# sgl

## Requirements

- C++23 compiler (`g++`) and `gcc` (for GLAD)
- `make`
- OpenGL, GLFW, and GLM development headers
- `curl` and `tar` (if using `scripts/init.sh`)

## Install

Create a new project from `main`:

```bash
curl -fsSL https://raw.githubusercontent.com/C0play/sgl/main/scripts/init.sh | bash -s -- my_project
```

Create a new project from a specific tag, branch, or commit:

```bash
curl -fsSL https://raw.githubusercontent.com/C0play/sgl/main/scripts/init.sh | bash -s -- my_project v0.1.0
```

Update `libs/sgl/` in an existing project from `main`:

```bash
curl -fsSL https://raw.githubusercontent.com/C0play/sgl/main/scripts/init.sh | bash -s -- --sync my_project
```

Update `libs/sgl/` in an existing project from a specific tag, branch, or commit:

```bash
curl -fsSL https://raw.githubusercontent.com/C0play/sgl/main/scripts/init.sh | bash -s -- --sync my_project v0.1.0
```

## License

Licensed under the [GNU AGPLv3](LICENSE).
