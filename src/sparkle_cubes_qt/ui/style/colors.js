.pragma library

function _parts(hex) {
    var text = String(hex).replace("#", "");
    if (text.length === 8) text = text.substring(2);
    if (text.length === 3) {
        text = text[0] + text[0] + text[1] + text[1] + text[2] + text[2];
    }
    return [
        parseInt(text.substring(0, 2), 16),
        parseInt(text.substring(2, 4), 16),
        parseInt(text.substring(4, 6), 16)
    ];
}

function withAlpha(hex, alpha) {
    var p = _parts(hex);
    var a = Math.round(Math.max(0, Math.min(1, alpha)) * 255);
    var ah = a.toString(16);
    if (ah.length < 2) ah = "0" + ah;
    function h(v) { var s = v.toString(16); return s.length < 2 ? "0" + s : s; }
    return "#" + ah + h(p[0]) + h(p[1]) + h(p[2]);
}
