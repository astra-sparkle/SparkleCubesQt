.pragma library

function colorFor(source) {
    var key = (source || "").toLowerCase();
    if (key === "arch") return "#1793d1";
    if (key === "aur") return "#c77d00";
    if (key === "flatpak") return "#3d6fb4";
    if (key === "plasmoid") return "#7d3f98";
    if (key === "npm") return "#a83a33";
    return "#5a646c";
}

function labelFor(source) {
    var key = (source || "").trim();
    if (!key) return "";
    if (key.toLowerCase() === "arch") return "Arch";
    if (key.toLowerCase() === "aur") return "AUR";
    if (key.toLowerCase() === "flatpak") return "Flatpak";
    if (key.toLowerCase() === "plasmoid") return "Plasmoid";
    return key.toUpperCase();
}
