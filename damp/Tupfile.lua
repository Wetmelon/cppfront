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
sources.extra_inputs = headers

local exes = tup.foreach_rule(
    sources,
    '^j CXX %B^ ' .. CXX .. ' ' .. CXXFLAGS .. ' ' .. WARNINGS .. ' ' .. INCLUDES .. ' %f ' .. LDFLAGS .. ' -o %o',
    'build/bin/%B.exe'
)

tup.foreach_rule(exes, '^ RUN %B^ sh -c "./%f > %o"', 'build/obj/%B.out')
