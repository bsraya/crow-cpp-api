#pragma once

#include <filesystem>
#include <string>
#include "crow.h"

inline crow::Blueprint createImageRoutes() {
  CROW_LOG_INFO << "Creating and registering image routes blueprint ...";
  crow::Blueprint bp("images", "images.html");

  std::string template_path = std::string(PROJECT_SOURCE_DIR) + "/templates";
  if (!std::filesystem::exists(template_path + "/images.html")) {
		CROW_LOG_ERROR << "Template image.html does not exist in the base directory!";
    return bp;
	}

  CROW_BP_ROUTE(bp, "")([](){
    CROW_LOG_INFO << "SUCCESS: /images/ route was matched!";

    crow::mustache::template_t page = crow::mustache::load("images.html");

    crow::json::wvalue context;
    context["page_title"] = "Image Page";
    context["body_content"] = "This is the Image endpoint";
    
    return page.render(context);
  });

  CROW_BP_ROUTE(bp, "/<int>")([](int image_id){
    CROW_LOG_INFO << "SUCCESS: /images/<int>/ was matched";
    crow::json::wvalue context;
    context["message"] = "Fetching image with ID: " + std::to_string(image_id);

    return context;
  });

  return bp;
}
