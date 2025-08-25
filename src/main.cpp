#include <fmt/core.h>
#include <crow.h>
#include <crow/mustache.h>
#include "middleware/TimingMiddleware.h"
#include <string>
#include "routes/image_routes.h"
#include <filesystem>

int main() {
	crow::App<TimingMiddleware> app;

	app.concurrency(2);
	
	std::string template_path = std::string(PROJECT_SOURCE_DIR) + "/templates";
	crow::mustache::set_base(template_path);

	CROW_ROUTE(app, "/")([](){
		crow::mustache::template_t page = crow::mustache::load("main.html");

		crow::json::wvalue context;
		context["page_title"] = "My Awesome C++ Website";
		context["body_content"] = "This content was dynamically rendered by the Crow framework!";
		return page.render(context);
	});

	auto image_bp = createImageRoutes();
	app.register_blueprint(image_bp);

	app.port(18018).run();
}
