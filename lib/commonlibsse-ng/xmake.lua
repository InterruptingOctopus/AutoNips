add_rules("mode.debug", "mode.release")

target("AutoNips")
    set_kind("shared")
    set_languages("c++23")
    add_rules("commonlibng.plugin", {
        name = "AutoNips",
        author = "InterruptingOctopus",
        description = "Natively positions and synchronizes Magic Nipple nodes to body morphs.",
        version = "1.0.0"
    })

    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    
    add_packages("commonlibng")