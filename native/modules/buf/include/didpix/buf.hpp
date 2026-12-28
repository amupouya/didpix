#pragma once

/// @file
/// Checked host memory operations. All views borrow existing live objects.
/// Keep the owner and its addresses stable for the entire use of a view.
/// For deferred work, retain the owner and form a view inside its lifetime.

#include <didpix/buf/size.hpp>
#include <didpix/buf/view.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/buf/batch.hpp>
