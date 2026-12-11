/*
 *    This file is part of darktable,
 *    Copyright (C) 2017-2020 darktable developers.
 *
 *    darktable is free software: you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation, either version 3 of the License, or
 *    (at your option) any later version.
 *
 *    darktable is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 *
 *    You should have received a copy of the GNU General Public License
 *    along with darktable.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <glib.h>
#include <gmodule.h>

GList *dt_module_load_modules(const char *subdir,
                              const size_t module_size,
                              int (*load_module_so)(void *module,
                                                    const char *libname,
                                                    const char *plugin_name),
                              void (*init_module)(void *module),
                              gint (*sort_modules)(gconstpointer a, gconstpointer b));

#ifdef __APPLE__
// dlsym() on the handle g_module_open() returns goes on to search every
// library the plugin links: about 0.2 ms for each function a plugin does not
// implement, which is most of the time it takes to load the plugins. the
// handle returned here limits the search to the plugin itself. it is never
// closed, so the plugin has to be resident
void *dt_module_symbols_open(const char *libname);
// same contract as g_module_symbol(), which is what looks the function up
// when dt_module_symbols_open() could not provide a handle
gboolean dt_module_symbol(GModule *module,
                          void *symbols,
                          const char *name,
                          gpointer *symbol);
#endif

// clang-format off
// modelines: These editor modelines have been set for all relevant files by tools/update_modelines.py
// vim: shiftwidth=2 expandtab tabstop=2 cindent
// kate: tab-indents: off; indent-width 2; replace-tabs on; indent-mode cstyle; remove-trailing-spaces modified;
// clang-format on
