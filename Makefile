all: build

build-wasm:
	docker compose run emscripten

build-web:
	cd web && bun run build

build: build-wasm build-web

dev:
	cd web && bun run dev

clean:
	docker compose down --remove-orphans

fclean:
	docker compose down --volumes --rmi all --remove-orphans

.PHONY: build-wasm build-web build dev clean fclean