// =============================================================================
// Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
// Copyright (C) 2026 - UTC - Stéphane MOTTELET
//
//  This file is distributed under the same license as the Scilab package.
// =============================================================================

// <-- TEST WITH GRAPHIC -->
// <-- NO CHECK REF -->

// <-- Non-regression test for bug 17524 -->
//
// <-- Bugzilla URL -->
// https://gitlab.com/scilab/scilab/-/issues/17524
//
// <-- Short Description -->
// Most colormaps are not coherent when size changes

cmaps=["autumn"
"bone"
"cool"
"copper"
"gray"
"hot"
"jet"
"ocean"
"parula"
"pink"
"rainbow"
"spring"
"summer"
"turbo"
"white"
"winter"
"blues"
"BrBG"
"BuGn"
"BuPu"
"coolwarm"
"GnBu"
"greens"
"greys"
"oranges"
"OrRd"
"PiYG"
"PRGn"
"PuBu"
"PuBuGn"
"PuOr"
"PuRd"
"purples"
"RdPu"
"RdYlBu"
"RdYlGn"
"reds"
"spectral"
"RdBu"
"RdGy"
"YlGn"
"YlGnBu"
"YlOrBr"
"YlOrRd"];
k=0;
for cmap=cmaps'
  c=evstr(cmap);
  c1 = c(7);
  c2 = c(127);
  assert_checkequal(c1($,:),c2($,:));
end
