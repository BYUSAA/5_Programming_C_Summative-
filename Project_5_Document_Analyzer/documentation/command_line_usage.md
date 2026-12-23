# Command-line usage

## Syntax

```bash
./build/document_analyzer <keyword> <file1> [file2 ...]
```

Example from the project directory:

```bash
./build/document_analyzer "IoT" \
  input/sample/document1.txt \
  input/sample/document2.txt \
  input/sample/document3.txt
```

The keyword is one argument. Quote a phrase containing spaces:

```bash
./build/document_analyzer "machine learning" input/sample/document1.txt
```

## Validation

- Keyword is required, non-empty and shorter than the configured maximum.
- At least one input path is required.
- At most 256 input files are accepted.
- Every path must fit the result buffer.
- Invalid arguments return non-zero and show usage or validation details.

## Output

The terminal shows each worker's creation, processing, completion/error and join result, followed by a summary. Reports are placed under `reports/generated/`.
