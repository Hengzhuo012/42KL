install:
	command -v uv > /dev/null 2>&1 || python3 -m pipx install uv
	uv sync

run:
	uv run python -m src \
	--functions_definition data/input/functions_definition.json \
	--input data/input/function_calling_tests.json \
	--output data/output/function_calls.json

debug:
	uv run python3 -m pdb a_maze_ing.py config.txt

lint:
	uv run flake8 .
	uv run mypy . --warn-return-any --warn-unused-ignores --ignore-missing-imports --disallow-untyped-defs \
	--check-untyped-defs

lint-strict:
	uv run flake8 .
	uv run mypy . --strict

clean:
	find . -path ./.venv -prune -o -type d \
		\( -name __pycache__ -o -name .mypy_cache \
		-o -name .pytest_cache -o -name .ruff_cache \) \
		-exec rm -rf {} +
	rm -rf build dist

fix:
	uvx ruff format --line-length 79 .
	uvx ruff check --fix --select E,W,F .

.PHONY: install run debug lint lint-strict clean fix
.SILENT: install run debug lint lint-strict clean fix