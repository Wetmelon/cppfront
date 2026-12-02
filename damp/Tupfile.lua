-- cppfront from this tree's source, then every experiment here: lowered by that cppfront,
-- compiled with Damp's flags, and run. A run that exits nonzero fails the build.

tup.rule('../source/cppfront.cpp', '^j CXX cppfront^ ' .. CXX .. ' -std=c++20 -O2 %f -static -o %o', CPPFRONT)

-- The .h2 headers first: an experiment includes its lowering, build/<name>.h.
local headers = tup.foreach_rule(
    { '*.h2', extra_inputs = { CPPFRONT } },
    '^o CPPFRONT %f^ sh -c "./' .. CPPFRONT .. ' ' .. CPPFRONT_FLAGS .. ' %f -o %o"',
    'build/%B.h'
)

local sources = tup.foreach_rule(
    { '*.cpp2', extra_inputs = { CPPFRONT } },
    '^o CPPFRONT %f^ sh -c "./' .. CPPFRONT .. ' ' .. CPPFRONT_FLAGS .. ' %f -o %o"',
    'build/cpp/%B.cpp'
)
-- damp.rev (written by make) names the Damp these build against: a new one rebuilds them
local damp_inputs = { 'damp.rev' }
for _, h in ipairs(headers) do damp_inputs[#damp_inputs + 1] = h end
sources.extra_inputs = damp_inputs

local exes = tup.foreach_rule(
    sources,
    '^j CXX %B^ ' .. CXX .. ' ' .. CXXFLAGS .. ' ' .. WARNINGS .. ' ' .. INCLUDES .. ' %f ' .. LDFLAGS .. ' -o %o',
    'build/bin/%B.exe'
)

tup.foreach_rule(exes, '^ RUN %B^ sh -c "./%f > %o"', 'build/obj/%B.out')

-- Freestanding mode (cppfront -freestanding, CPP2_FREESTANDING in cpp2util.h): cart_pole as
-- firmware, and freestanding/*.cpp2, which only this mode builds, lowered into build/freestanding/.
-- Damp's contract checks (C:/workspace/damp/tools/contract_check.sh), here for cpp2util.h:
local CHECK = 'sh tools/freestanding-check.sh'
local LOWER_FREESTANDING = '^o CPPFRONT -freestanding %f^ sh -c "./' .. CPPFRONT .. ' ' ..
    CPPFRONT_FLAGS .. ' -freestanding %f -o %o"'

-- cart_pole.cpp2 includes cart_pole.h, its deploy header, lowered in the same mode beside it (its
-- leading #include lands before the .cpp's own CPP2_FREESTANDING)
local fs_cart_pole_h = tup.rule({ 'cart_pole.h2', extra_inputs = { CPPFRONT } }, LOWER_FREESTANDING,
    'build/freestanding/%B.h')
local fs_cart_pole = tup.rule({ 'cart_pole.cpp2', extra_inputs = { CPPFRONT } }, LOWER_FREESTANDING,
    'build/freestanding/%B.cpp')
local fs_sources = tup.foreach_rule({ 'freestanding/*.cpp2', extra_inputs = { CPPFRONT } },
    LOWER_FREESTANDING, 'build/freestanding/%B.cpp')

-- The lowerings given, as inputs of a check
local function checked(...)
    local inputs = { extra_inputs = { 'tools/freestanding-check.sh', fs_cart_pole_h[1], 'damp.rev' } }
    for _, files in ipairs({ ... }) do
        for _, f in ipairs(files) do inputs[#inputs + 1] = f end
    end
    return inputs
end

-- embedded: every header cpp2util.h includes in this mode is freestanding (host g++)
tup.foreach_rule(checked(fs_cart_pole, fs_sources),
    '^ EMBEDDED %B^ ' .. CHECK .. ' embedded "' .. CXX .. '" %f %o ../include -std=c++20 -I' .. DAMP_INC,
    'build/freestanding/%B.embedded.ok')

-- warnings: freestanding/*.cpp2 built and run on the host under Damp's warnings with -Werror, and
-- cpp2util.h through -I, not -isystem; a run that exits nonzero fails the build
local fs_exes = tup.foreach_rule(fs_sources,
    '^j CXX %B (freestanding)^ ' .. CXX .. ' ' .. CXXFLAGS .. ' ' .. WARNINGS .. ' -Werror -I../include %f ' ..
    LDFLAGS .. ' -o %o',
    'build/freestanding/bin/%B.exe')
tup.foreach_rule(fs_exes, '^ RUN %B (freestanding)^ sh -c "./%f > %o"', 'build/freestanding/%B.out')

-- freestanding: Cortex-M4F objects, under the same warnings. freestanding/*.cpp2 with
-- -ffreestanding, where libstdc++ refuses every hosted header. cart_pole with Damp's ETL profile
-- (freestanding/damp_profile.hpp) and without it: etl/limits.h includes <math.h>, which libstdc++
-- 14 maps to its <cmath>, a hosted header.
local ARM = CHECK .. ' compile "' .. ARM_CXX .. '" %f %o -std=c++20 ' .. ARM_FLAGS ..
    ' -Os -ffast-math -fno-exceptions -fno-rtti ' .. WARNINGS .. ' -Werror'
tup.foreach_rule(checked(fs_cart_pole),
    '^ ARM %B^ ' .. ARM .. ' -Ifreestanding -I' .. DAMP_INC .. ' -isystem ' .. ETL_INC .. ' -I../include',
    'build/freestanding/arm/%B.o')
tup.foreach_rule(checked(fs_sources),
    '^ ARM %B^ ' .. ARM .. ' -ffreestanding -I../include',
    'build/freestanding/arm/%B.o')
