//TODO:
// lines(10) avec arret de la console
//docking

// bonus
// erreur help sans .jar
// latex
// formatting output (html)


let resetHisto = false;

$(document).ready(() => {
    hideWindow();

    $(".prompt").text("--> ");
    document.addEventListener('keyup', function(event) {
        if (event.key == "I" && event.ctrlKey && event.shiftKey) {
            Scilab({request: "devtools"});
            event.preventDefault();
            return;
         }

         if (event.key == "R" && event.ctrlKey && event.shiftKey) {
            Scilab({request: "reload"});
            event.preventDefault();
            return;
         }
    });

    $("body").on( "contextmenu", function() {
        Scilab({request: "contextmenu"});
    });

    $(".output").on("click", (e) => {
        if (window.getSelection().toString() == "") {
            $(".input").focus();
            e.preventDefault();
            e.stopPropagation();
        } else {
            e.stopPropagation();
        }
    });

    $(".console").on("click", (e) => {
        hideWindow();
        $(".input").focus();
        Scilab({request: "focus"});
    })

    $("body").on("mouseup", function(e) {
        console.log("mouseup");

        if (window.getSelection) {
            var txt = window.getSelection();
        } else if (document.getSelection) {
            var txt = document.getSelection();
        } else if (document.selection) {
            var txt = document.selection.createRange().text;
        }

        console.log("selection", txt.toString());
        Scilab({request: `select::${txt.toString()}`});
    });

    $(".console").on("keypress", function (e) {
        $(".input").focus();

        switch (e.key) {
            case "Enter":
                if (isCompletion()) {
                    let pattern = $(".completion").data("pattern");
                    updateInput(pattern, $(".listitem.selected").data("entry"));
                    hideWindow();
                    e.preventDefault();
                    e.stopPropagation();
                } else {
                    sendCommand($(".input").val());
                    e.preventDefault();
                }
                break;
            default:
                resetHisto = true;
                break;
        }
    });

    $(".console").on("keyup", function(e) {
        if (e.key == "ArrowUp" || e.key == "ArrowDown") {
            return;
        }

        if (isCompletion()) {
            openCompletion(false);
        }
    })

    $(".console").on("keydown", function(e) {
        switch (e.key) {
            case "ArrowUp":
                if (isCompletion()) {
                    updateSelection(-1);
                    e.preventDefault();
                    e.stopPropagation();
                } else {
                    getPreviousHistory();
                    e.preventDefault();
                }
                break;
            case "PageUp": {
                if (isCompletion()) {
                    updateSelection(-6);
                    e.preventDefault();
                    e.stopPropagation();
                }
                break;
            }
            case "ArrowDown":
                if (isCompletion()) {
                    updateSelection(+1);
                    e.preventDefault();
                    e.stopPropagation();
                } else {
                    getNextHistory();
                    e.preventDefault();
                }
                break;
            case "PageDown": {
                if (isCompletion()) {
                    updateSelection(+6);
                    e.preventDefault();
                    e.stopPropagation();
                }
                break;
            }
            case "Escape":
                if (isCompletion()) {
                    hideWindow();
                    e.preventDefault();
                    e.stopPropagation();
                } else {
                    clearInput();
                    resetHisto = true;
                }
                break;
            case "Tab":
                if (isCompletion()) {
                    let pattern = $(".completion").data("pattern");
                    updateInput(pattern, $(".listitem.selected").data("entry"));
                    hideWindow();
                } else {
                    openCompletion(true);
                }

                e.preventDefault();
                break;
            case " ":
                if (e.ctrlKey) {
                    openCompletion(true);
                    e.preventDefault();
                }
                break;
            case "z":
                if (e.ctrlKey) {
                    e.preventDefault();
                }
                break;
            case "c":
                if (e.ctrlKey) {
                    if (isInputDisabled()) {
                        console.log("interrupt");
                        Scilab({
                            request: "interrupt"
                        })
                        e.preventDefault();
                    } else {
                        //clearInput if focus is in intput and there is no selection
                        if (document.activeElement == $(".input")[0]) {
                            if ($(".input")[0].selectionStart == $(".input")[0].selectionEnd) {
                                clearInput();
                                e.preventDefault();
                            }
                        }
                    }
                }
                break;
            case "F1":
                Scilab({request: `help::${getSelectedText()}`});
                break;
            }
    })

    //paste in .input is disable to ensure all paste operations arrive here
    $("body").on("paste", function(e) {
        Scilab({request: "paste"});
        e.preventDefault();
    });

    $(".output").on("cut", function(e) {
        copyAction();
    })

    //needed to allow drag and drop
    $(".console").on("dragover", function(e) {
        e.preventDefault();
    });

    $(".console").on("drop", async function(e) {
        e.preventDefault();
        let data = e.originalEvent.dataTransfer.items;
        for (let i = 0; i < data.length; i += 1) {
            if (data[i].kind === "string") {
                data[i].getAsString((s) => {
                    let start = $(".input")[0].selectionStart;
                    let end = $(".input")[0].selectionEnd;
                    let text = $(".input").val();
                    let res = text.substring(0, start);
                    res += s;
                    $(".input")[0].selectionStart = res.length;
                    $(".input")[0].selectionEnd = $(".input")[0].selectionStart
                    res += text.substring(end);
                    $(".input").val(res);
                    $(".input").focus();
                });
                return;
            }

            if (data[i].kind === "file") {
                Scilab({
                    request: `file::${data[i].name}`
                })
                return;
            }
        }
    });

    Scilab({request: `ready::${getBackground()}::${getForeground()}`});
    adjustInputSize();
    updateSize();
});

function sendCommand(cmd) {
    Scilab({request: `input::${cmd}`});
    clearInput();
    adjustInputSize();
    resetHisto = true;
}

function isCompletion() {
    return $(".window").is(":visible");
}

function openCompletion(autovalid) {
    let cmd = $(".input").val();
    let pos = $(".input")[0].selectionStart

    if (cmd != "") {
        Scilab({
            request: `completion::${cmd}::${pos}`,
            onSuccess: (res) => {
                res = JSON.parse(res);
                console.log("completion", cmd, pos, res);
                if (res.entries.length == 0) {
                    clearContent();
                    return;
                }

                if (autovalid && res.entries.length == 1) {
                    updateInput(res.pattern, res.entries[0])
                } else {
                    clearContent();
                    $(".completion").data("pattern", res.pattern);
                    res.entries.forEach(r => {
                        addEntry(r.entry, r.type);
                    })

                    showWindow();
                }
            }
        });
    }
}

function updateInput(pattern, entry) {
    console.log("updateInput", pattern, entry);

    if (entry == undefined) {
        hideWindow();
        return;
    }

    let input = $(".input").val();
    let start = input.substring(0, $(".input")[0].selectionStart);
    let middle = entry.entry;
    let end = input.substring($(".input")[0].selectionEnd);

    console.log("updateInput", `${start}::${middle}::${entry.type}::${end}`);
    Scilab({
        request: `completeline::${start}::${middle}::${entry.type}::${end}`,
        onSuccess: (res) => {
            console.log("completeline", res);
            let idx = res.lastIndexOf(entry.entry);
            $(".input").val(res);
            if (idx != -1) {
                $(".input")[0].selectionStart = idx + entry.entry.length;
                $(".input")[0].selectionEnd = $(".input")[0].selectionStart;
            }

            console.log("type", entry.type);
            if (entry.type == "Directory") {
                openCompletion(true);
            }
        }
    })
}

function getPreviousHistory() {
    //get data before caret
    let c = $(".input")[0];
    let str = c.value.substring(0, c.selectionStart);
    Scilab({request: `previous::${str}::${resetHisto}`, onSuccess: res => $(".input").val(res)});
    resetHisto = false;
}

function getNextHistory() {
    //get data before caret
    let c = $(".input")[0];
    let str = c.value.substring(0, c.selectionStart);
    Scilab({request: `next::${str}::${resetHisto}`, onSuccess: res => $(".input").val(res)});
    resetHisto = false;
}

function adjustInputSize() {
    let c = $(".input")[0]
    c.style.height = "5px";
    c.style.height = `${c.scrollHeight}px`;
}

function isInputDisabled() {
    return $(".input-group").hasClass("hide-input");
}

function disableInput() {
    console.log("disableInput");
    $(".input-group").addClass("hide-input");
    $(".console").focus();
    $("body").addClass(".progress");
}

function enableInput() {
    console.log("enableInput");
    $(".input-group").removeClass("hide-input");
    $(".input").focus();
    $("body").removeClass(".progress");
}

function clearInput() {
    $(".input").val("");
    $(".input").focus();
}

function clearConsole() {
    let loopTI = setInterval(() => {
        if (refreshTO == null) {
            $(".output").children().remove();
            clearInterval(loopTI);
            Scilab({request: "cleared"});
        } else {
            console.log("loop clear");
        }
    }, 20);
}

var output = [];
var refreshTO = null;
function fromJava(msg) {
    switch(msg.type)
    {
        case "lock-input":
            disableInput();
            break;
        case "unlock-input":
            enableInput();
            break;
        case "clear":
            clearConsole();
            break;
        case "blur":
            $(".input").blur();
            break;
        case "output":
            if (output.length > 0 && output[output.length-1].style == msg.data2) {
                output[output.length-1].text += msg.data1
            } else {
                output.push({style: msg.data2, text: msg.data1});
            }

            if (refreshTO == null) {
                refreshTO = setTimeout(() => {
                    output.forEach(o => {
                        let last = $(".output").children(":last-child")
                        let idx = o.text.indexOf("\r")
                        while (idx != -1) {
                            let previousPart = o.text.substring(0, idx);
                            let nextPart = o.text.substring(idx+1);
                            let arr = previousPart.split("\n");
                            if (arr.length == 1) {//look in previous lines
                                let arr2 = last[0].innerHTML.split("\n");
                                arr2[arr2.length - 1] = ""; //remove last line content
                                last[0].innerHTML = arr2.join("\n");
                            }

                            arr[arr.length-1] = "";
                            o.text = arr.join("\n");
                            o.text += nextPart;

                            idx = o.text.indexOf("\r");
                        }

                        if (last.hasClass(o.style)) {
                            last[0].innerHTML += o.text;
                        } else {
                            $(".output")[0].innerHTML += `<pre class="${o.style}">${o.text}</pre>`;
                        }
                    })

                    let c = $(".console")[0];
                    let lines = c.scrollHeight / 15;
                    if (lines > 10000 * 1.5) {
                        console.log("clear output");
                        let arr = $(".output").children(":last-child")[0].innerHTML.split("\n");
                        arr = arr.slice(-10000);
                        $(".output").children(":last-child")[0].innerHTML = arr.join("\n");
                    }

                    updateScrollView();
                    output = [];
                    refreshTO = null;
                }, 10);
            }
            break;
        case "bgcolor":
            //console.log("bgcolor", msg.data1);
            $("body").css("background-color", msg.data1)
            break;
        case "fgcolor":
            //console.log("fgcolor", msg.data1);
            $("body").css("color", msg.data1)
            break;
        case "caret": {
            $("body").css("caret-color", msg.data1)
        }
        case "cut":
            copyAction(msg.data1);
            deleteSelection();
            break;
        case "copy":
            copyAction(msg.data1);
            break;
        case "paste":
            pasteAction(msg.data1);
            break;
        case "prompt":
            console.log("prompt", msg.data1);
            $(".prompt").text(msg.data1);
            break;
        case "debug":
            let keys = Object.keys(msg);
            let key1 = keys.includes("data1");
            let key2 = keys.includes("data2");
            let key3 = keys.includes("data3");
            let key4 = keys.includes("data4");

            if (key4 && key3 && key2 && key1) {
                console.log("debug", [msg.data1, msg.data2, msg.data3, msg.data4]);
            } else if (key3 && key2 && key1) {
                console.log("debug", [msg.data1, msg.data2, msg.data3]);
            } else if (key2 && key1) {
                console.log("debug", [msg.data1, msg.data2]);
            } else if (key1) {
                console.log("debug", [msg.data1]);
            }
            break;
        case "focus":
            $(".input").focus();
            break;
        case "selectall":
            var range = document.createRange();
            range.selectNode($(".output")[0]);
            window.getSelection().removeAllRanges();
            window.getSelection().addRange(range);
            break;
        default:
            console.log(msg);
            break;
        }
}

function getSelectedText() {
    let text = "";

    if (window.getSelection) {
        text = window.getSelection().toString();
    } else if (document.selection && document.selection.type != "Control") {
        text = document.selection.createRange().text;
    }

    return text;
}

function deleteSelection() {
    let start = $(".input")[0].selectionStart;
    let end = $(".input")[0].selectionEnd;
    if (start != end) {
        let text = $(".input").val();
        let res = text.substring(0, start);
        res += text.substring(end);
        $(".input").val(res);
    }
}

function copyAction() {
    let text = getSelectedText();
    console.log("getSelectedText", text);
    Scilab({
        request: `copy::${text}`
    });
}

function pasteAction(clipText) {
    console.log("pasteAction", clipText);

    if (clipText.slice(-1) == "\n") {
        console.log("paste with \\n ending");
        sendCommand(clipText);
        return;
    }

    let c = $(".input")[0];
    let start = c.selectionStart;
    let end = c.selectionEnd;
    var before = c.value.slice(0, start);
    var after = c.value.slice(end);

    c.value = before + clipText + after;
    c.setSelectionRange(start + clipText.length, start + clipText.length);
    $(".input").focus();
    adjustInputSize();

    updateScrollView();

    resetHisto = true;
}

function updateScrollView() {
    let c  = $(".console")[0];
    c.scrollTo(0, c.scrollHeight);
}

function updateSize() {
    console.log("updateSize");
    let c = $("body");
    let h = c[0].scrollHeight;
    let w = c[0].scrollWidth;
    Scilab({request: `size::${w}::${h}::${getConsoleSize().join("::")}`});
}

function getConsoleSize() {
    let rect = getStringWidth("0123456789");
    console.log("getConsoleSize", rect);
    return [Math.floor((($("body").width() - $(".prompt").width()) / rect.width * 10)),
        Math.floor((($("body").height() - $(".input-group").height()) / rect.height))];
}

function getStringWidth(s) {
    $(".ghost").text(s);
    return $(".ghost")[0].getBoundingClientRect();
}

/* completion */
function showWindow() {
    let width = getStringWidth($(".input").val().substring(0, $(".input")[0].selectionStart)).width;
    let left = $(".input")[0].getBoundingClientRect().x + width;
    $(".window").css("left", left);

    $(".listitem:first-child").addClass("selected");
    $(".completion").show();
    updateScrollView();
}

function hideWindow() {
    $(".completion").hide();
    $(".input").focus();
}

function clearContent() {
    $(".listbox").children().remove();
}

function addEntry(entry, type) {
    let li = $("<li>").addClass("listitem").data("entry", {entry, type});
    li.append($("<div>").addClass("listentry").text(entry));
    li.append($("<div>").addClass("listpad"));
    li.append($("<div>").addClass("listtype").text(type));
    li.click((e) => {
        let pattern = $(".completion").data("pattern");
        updateInput(pattern, $(e.target).parent().data("entry"));
        hideWindow();
    });

    $(".listbox").append(li);
}

function updateSelection(increment) {
    let count = $(".listbox").children().length;
    let idx = $(".listitem.selected").index();
    idx += increment + 1;
    if (idx > count) {
        idx = 1;
    }

    if (idx <= 0) {
        idx = count;
    }

    let win = $(".completion .window")[0];
    let selected = $(`.listbox li:nth-child(${idx})`);
    $(".listitem").removeClass("selected");
    selected.addClass("selected");
    selected[0].scrollIntoView({
        block: "nearest",
        inline: "start",
        behavior: "auto"
    });
}

function rgb2array(c) {
    function hex(x) {
        return ("0" + parseInt(x).toString(16)).slice(-2);
    }

    c = c.match(/^rgb\((\d+),\s*(\d+),\s*(\d+)\)$/);
    return hex(c[1]) + hex(c[2]) + hex(c[3]);
}

function getForeground() {
    return rgb2array($("body").css("color"));
}

function getBackground() {
    return rgb2array($("body").css("background-color"));
}