const button = document.getElementById("play");
const fs = document.getElementById("fullscreen");

let wakeLock = null;

try {
    wakeLock = await navigator.wakeLock.request("screen");
} catch (err) {
    const status = document.createElement("div");
    status.id = "status";
    status.textContent = "Failed to request wake lock: " + err.message;
    // document.body.appendChild(status);
}

function toggleFullscreen() {
    if (
        !document.fullscreenElement && // Chrome / Standard
        !document.webkitFullscreenElement
    ) {
        // Safari / Vieux Chrome

        var elem = document.documentElement;
        if (elem.requestFullscreen) {
            elem.requestFullscreen();
        } else if (elem.webkitRequestFullscreen) {
            elem.webkitRequestFullscreen();
        }
    } else {
        if (document.exitFullscreen) {
            document.exitFullscreen();
        } else if (document.webkitExitFullscreen) {
            document.webkitExitFullscreen();
        }
    }
}

function openFullscreen() {
    var elem = document.documentElement;
    if (elem.requestFullscreen) {
        elem.requestFullscreen();
    } else if (elem.webkitRequestFullscreen) {
        /* Safari/Chrome */
        elem.webkitRequestFullscreen();
    }
}

button.addEventListener("click", () => {
    console.log("clicked");
    const video = document.createElement("img");
    video.src = "/stream";
    video.id = "stream";
    video.attributes.allow = "screen-wake-lock";
    document.body.appendChild(video);
    button.style.visibility = "hidden";
});

fs.addEventListener("click", () => {
    toggleFullscreen();
});

document.addEventListener("visibilitychange", async () => {
    if (wakeLock !== null && document.visibilityState === "visible") {
        requestWakeLock();
    }
});
