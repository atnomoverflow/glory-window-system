-- premake
workspace("GloryWindowSystem")
architecture("x64")
configurations({ "Debug", "Release", "DebugDLL", "ReleaseDLL" })
local lang = "C++"
local outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

project("GloryWindowSystem")
	kind("SharedLib")
	language(lang)
	targetdir("bin/" .. outputdir .. "%{prj.name}")
	objdir("bin-int/" .. outputdir .. "%{prj.name}")
	files("%{prj.name}/Src/**.cpp", "%{prj.name}/Include/**.h*")
	includedirs {"%{prj.name}/Include"}
	defines {"GLORY_BUILD_DLL"}
	filter("system:linux")
		links {"dl"}
		cppdialect("C++20")
		staticruntime("On")
		systemversion("latest")
		defines({
			"GLORY_WAYLAND",
			"GLORY_PLATFORM_LINUX",
			"GLORY_BUILD_SHARED",
		})
	filter({ "configurations:DebugDLL" })
		buildoptions({ "-Wall", "-Werror" })
		defines("Debug")
		symbols("On")
	filter("configurations:ReleaseDLL")
		defines("Release")
		buildoptions({ "-Wall", "-Werror" })
		optimize("On")
project("Sandbox")
	location("%{prj.name}")
	kind("ConsoleApp")
	language(lang)
	includedirs({
		"GloryWindowSystem/Include",
	})
	targetdir("bin/" .. outputdir .. "%{prj.name}")
	objdir("bin-int/" .. outputdir .. "%{prj.name}")

	files("%{prj.name}/Src/**.cpp", "%{prj.name}/Include/**.hpp")
	links({ "GloryWindowSystem","wayland-client" })
	filter("system:windows")
		cppdialect("C++20")
		staticruntime("On")
		systemversion("latest")
		defines({
			"GLORY_PLATFORM_WINDOWS",
		})

	filter("system:linux")
		cppdialect("C++20")
		staticruntime("On")
		systemversion("latest")
		defines({
			"GLORY_WAYLAND",
			"GLORY_PLATFORM_LINUX",
		})

	filter({ "configurations:Debug" })
		buildoptions({ "-Wall", "-Werror" })
		defines("Debug")
		symbols("On")
	filter("configurations:Release")
		defines("Release")
		buildoptions({ "-Wall", "-Werror" })
		optimize("On")
