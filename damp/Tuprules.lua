-- Damp's build flags (C:/workspace/damp/Tuprules.lua) for the Cpp2 experiments.
--
-- Optional keys in tup.config at the repo root:
--   CONFIG_COMPILER_PATH=...  directory holding g++ (default: g++ on PATH)
--   CONFIG_DAMP_INC=...       Damp's include directory (default: the damp clone next to this one)

local function with_slash(path)
    if path ~= "" and path:sub(-1) ~= "/" and path:sub(-1) ~= "\\" then
        return path .. "/"
    end
    return path
end

CXX = with_slash(tup.getconfig("COMPILER_PATH")) .. "g++"

-- Relative to damp/, where the commands run: C:/workspace/damp/inc from C:/workspace/cppfront
-- and from a worktree beside it alike. Outside the tup tree, so a change there is not tracked.
DAMP_INC = tup.getconfig("DAMP_INC")
if DAMP_INC == "" then
    DAMP_INC = "../../damp/inc"
end

-- Damp's warning set, g++ flavour, and its flags as firmware builds them: no exceptions, no RTTI,
-- fast-math.
WARNINGS =
    "-Wall -Wextra -Wshadow -Wnon-virtual-dtor -Wold-style-cast -Wcast-align " ..
    "-Wunused -Woverloaded-virtual -Wpedantic -Wconversion -Wsign-conversion " ..
    "-Wnull-dereference -Wdouble-promotion -Wfloat-conversion -Wformat=2 -Wimplicit-fallthrough " ..
    "-Wmisleading-indentation -Wduplicated-cond -Wduplicated-branches -Wlogical-op -Wuseless-cast -Wno-psabi"
CXXFLAGS = "-O3 -std=c++20 -mtune=native -ffunction-sections -fdata-sections " ..
    "-fconstexpr-ops-limit=67108864 -ffast-math -fno-exceptions -fno-rtti"
-- cpp2util.h through -isystem: its own warnings are cppfront's (hsutter/cppfront#970), not ours.
INCLUDES = "-I" .. DAMP_INC .. " -isystem ../include -Ibuild"
-- -static, as Damp's runners: a shared libstdc++ comes from whatever is first on PATH.
LDFLAGS = "-Wl,--gc-sections -static"

CPPFRONT = "build/cppfront.exe"
CPPFRONT_FLAGS = "-q -fno-exceptions -fno-rtti"
