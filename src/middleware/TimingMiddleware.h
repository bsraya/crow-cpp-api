#pragma once

#include "crow.h"
#include <chrono>
#include <iostream>

struct TimingMiddleware{
	struct context {
		std::chrono::high_resolution_clock::time_point start_time;
	};

	void before_handle(crow::request& req, crow::response& res, context& ctx) {
		ctx.start_time = std::chrono::high_resolution_clock::now();
	}

	void after_handle(crow::request& req, crow::response& res, context& ctx) {
		auto end_time = std::chrono::high_resolution_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - ctx.start_time);

		CROW_LOG_INFO << "Request for " << req.url << " finished in " << duration.count() << " microseconds.";
	}
};
