#pragma once

#include <memory>
#include <vector>

#include "handlers/type_handler.h"

namespace plotconv {
	/// <summary>
	/// Returns every supported file type, in no particular order (a file must match exactly one). 
	/// </summary>
	const std::vector<std::unique_ptr<TypeHandler>>& registeredHandlers();
}
