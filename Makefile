.PHONY: all frontend backend run clean

BUILD_DIR ?= build
PORT ?= 8765

all: frontend backend

frontend:
	cd frontend && npm ci && npm run build

backend: frontend
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) -j

run: all
	$(BUILD_DIR)/backend/metricsd $(PORT)

clean:
	rm -rf $(BUILD_DIR) frontend/dist frontend/node_modules
