let resetHisto = false;
let scilabFont = null;

$(document).ready(async () => {
    hideWindow();

    await updateFont("Consolas", "", 13, "normal");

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
            focus();
            e.preventDefault();
            e.stopPropagation();
        } else {
            e.stopPropagation();
        }
    });

    $(".console").on("click", (e) => {
        hideWindow();
        focus();
        Scilab({request: "focus"});
    })

    $("body").on("mouseup", function(e) {
        if (window.getSelection) {
            var txt = window.getSelection();
        } else if (document.getSelection) {
            var txt = document.getSelection();
        } else if (document.selection) {
            var txt = document.selection.createRange().text;
        }

        Scilab({request: `select::${txt.toString()}`});
    });

    $(".console").on("keypress", function (e) {
        focus();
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
        if (isCompletion()) {
            if (e.key == "ArrowUp" || e.key == "ArrowDown") {
                e.preventDefault();
                return;
            }

            if (e.key == "PageUp" || e.key == "PageDown") {
                e.preventDefault();
                return;
            }

            if (e.key == "Home" || e.key == "End") {
                e.preventDefault();
                return;
            }

            openCompletion(false);
        }

        updateLatexML();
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
            case "Home":
                if (isCompletion()) {
                    updateSelection(0, "absolute");
                    e.preventDefault();
                    e.stopPropagation();
                }
                break;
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
            case "End":
                if (isCompletion()) {
                    updateSelection(-1, "absolute");
                    e.preventDefault();
                    e.stopPropagation();
                }
                break;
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
                        Scilab({
                            request: "interrupt"
                        })
                        e.preventDefault();
                    } else if ($(".output")[0].selectionStart == $(".output")[0].selectionEnd) {
                        return; //let browser copy selected content
                    } else if (document.activeElement == $(".input")[0]) {
                        if ($(".prompt").text() !== "--> " || //in multiline command
                            $(".input")[0].selectionStart == $(".input")[0].selectionEnd) { //selection in input
                            Scilab({
                                request: `interruptcommand::${$(".input").val()}`
                            })

                            e.preventDefault();
                        }
                    }
                }
                break;
            case "s":
                if (e.ctrlKey) {
                    if (e.ctrlKey) {
                        selectAllAction(true);
                        e.preventDefault();
                    }
                }
                break;
            case "a":
                if (e.ctrlKey) {
                    if (e.ctrlKey) {
                        lineBeginAction(true);
                        e.preventDefault();
                    }
                }
                break;
            case "e":
                if (e.ctrlKey) {
                    if (e.ctrlKey) {
                        lineEndAction(true);
                        e.preventDefault();
                    }
                }
                break;
            case "F1":
                Scilab({request: `help::${getSelectedText()}`});
                break;
        }

        let o = e.originalEvent;
        let s = shortcuts.filter(s => o.keyCode == s.keyCode && s.isALT == o.altKey && (o.ctrlKey || o.metaKey) == s.isCTRL);
        if (s.length != 0) {
            if (Object.keys(actionBinding).includes(s[0].action)) {
                console.log("action", s[0].action);
                actionBinding[s[0].action]();
            }
        }
    })

    //to resize input (scrollbar, ...)
    $(".input").on("input", (e) => {
        updateInputCols();
    });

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
                    setInputVal(res);
                    focus();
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
                if (res.entries.length == 0) {
                    clearContent();
                    return;
                }

                if (autovalid && res.entries.length == 1) {
                    updateInput(res.pattern, res.entries[0])
                } else {
                    clearContent();
                    $(".completion").data("pattern", res.pattern);
                    res.entries.forEach(r => addEntry(r.entry, r.type));
                    showWindow();
                }
            }
        });
    }
}

function updateInput(pattern, entry) {
    if (entry == undefined) {
        hideWindow();
        return;
    }

    let input = $(".input").val();
    let start = input.substring(0, $(".input")[0].selectionStart);
    let middle = entry.entry;
    let end = input.substring($(".input")[0].selectionEnd);

    Scilab({
        request: `completeline::${start}::${middle}::${entry.type}::${end}`,
        onSuccess: (res) => {
            let idx = res.lastIndexOf(entry.entry);
            setInputVal(res);
            if (idx != -1) {
                $(".input")[0].selectionStart = idx + entry.entry.length;
                $(".input")[0].selectionEnd = $(".input")[0].selectionStart;
            }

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
    Scilab({request: `previous::${str}::${resetHisto}`, onSuccess: res => setInputVal(res)});
    resetHisto = false;
}

function getNextHistory() {
    //get data before caret
    let c = $(".input")[0];
    let str = c.value.substring(0, c.selectionStart);
    Scilab({request: `next::${str}::${resetHisto}`, onSuccess: res => setInputVal(res)});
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
    $(".input-group").addClass("hide-input");
    $(".console").focus();
    $(".input").val("");
    $("body").addClass(".progress");
}

function enableInput() {
    $(".input-group").removeClass("hide-input");
    focus();
    $("body").removeClass(".progress");
}

function clearInput() {
    setInputVal("");
    focus();
}

function clearConsole() {
    let loopTI = setInterval(() => {
        if (refreshTO == null) {
            $(".output").children().remove();
            clearInterval(loopTI);
            Scilab({request: "cleared"});
        }
    }, 20);
}

var output = [];
var refreshTO = null;
async function fromJava(msg) {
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
                                last[0].textContent = arr2.join("\n");
                            }

                            arr[arr.length-1] = "";
                            o.text = arr.join("\n");
                            o.text += nextPart;

                            idx = o.text.indexOf("\r");
                        }

                        if (last.hasClass(o.style)) {
                            last[0].textContent += o.text;
                        } else {
                            let pre = $("<pre>").addClass(o.style);
                            pre.text(o.text);
                            $(".output").append(pre);
                            //$(".output")[0].innerHTML += `<pre class="${o.style}">${o.text}</pre>`;
                        }
                    })

                    let c = $(".console")[0];
                    let lines = c.scrollHeight / 15;
                    if (lines > 10000 * 1.5) {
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
            $("body").css("background-color", msg.data1)
            break;
        case "fgcolor":
            $("body").css("color", msg.data1)
            break;
        case "caret":
            $("body").css("caret-color", msg.data1)
            break;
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
            focus();
            break;
        case "selectall":
            selectAll();
            break;
        case "font":
            setTimeout(async () => {
                await updateFont(msg.data1, msg.data2, msg.data3, msg.data4 ? "bold" : "normal");
            }, 1);
            break;
        case "clear-shortcut":
            shortcuts = [];
            break;
        case "shortcut":
            shortcuts.push({
                action: msg.data1,
                keyCode: msg.data2,
                isCTRL: msg.data3,
                isALT: msg.data4
             });

            break;
        default:
            console.log("unmanaged msg", msg.type);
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
        setInputVal(res);
    }
}

function copyAction() {
    let text = getSelectedText();
    Scilab({
        request: `copy::${text}`
    });
}

function pasteAction(clipText) {

    if (clipText.slice(-1) == "\n") {
        let lines = clipText.split("\n");
        lines.forEach(l => sendCommand(l));
        return;
    }

    let c = $(".input")[0];
    let start = c.selectionStart;
    let end = c.selectionEnd;
    var before = c.value.slice(0, start);
    var after = c.value.slice(end);

    c.value = before + clipText + after;
    c.setSelectionRange(start + clipText.length, start + clipText.length);
    focus();
    adjustInputSize();

    updateScrollView();

    resetHisto = true;
}

function updateScrollView() {
    let c  = $(".console")[0];
    c.scrollTo(0, c.scrollHeight);
}

function updateSize() {
    let c = $("body");
    let h = c[0].scrollHeight;
    let w = c[0].scrollWidth;
    Scilab({request: `size::${w}::${h}::${getConsoleSize().join("::")}`});
}

function getConsoleSize() {
    let rect = getStringRect("0123456789");
    return [Math.floor((($("body").width() - $(".prompt").width()) / rect.width * 10)),
        Math.floor((($("body").height() - $(".input-group").height()) / rect.height))];
}

function getStringRect(s) {
    $(".ghost").text(s);
    return $(".ghost")[0].getBoundingClientRect();
}

/* completion */
function showWindow() {
    let width = getStringRect($(".input").val().substring(0, $(".input")[0].selectionStart)).width;
    let left = $(".input")[0].getBoundingClientRect().x + width;
    $(".window").css("left", left);

    $(".listitem:first-child").addClass("selected");
    $(".completion").show();
    updateSelection(0, "absolute");
    updateScrollView();
}

function hideWindow() {
    $(".completion").hide();
    focus();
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

function updateSelection(increment, mode) {
    let idx = 0;
    let count = $(".listbox").children().length;

    if (mode == "absolute") {
        idx = increment == 0 ? 1 : count;
    } else {
        let count = $(".listbox").children().length;
        idx = $(".listitem.selected").index();
        idx += increment + 1;
        if (idx > count) {
            idx = 1;
        }

        if (idx <= 0) {
            idx = count;
        }
    }

    selectCompletion(idx);
}

function selectCompletion(idx) {
    let selected = $(`.listbox li:nth-child(${idx})`);
    $(".listitem").removeClass("selected");
    selected.addClass("selected");
    selected[0].scrollIntoView({
        block: "nearest",
        inline: "start",
        behavior: "auto"
    });
}

function rgb2hex(c) {
    function hex(x) {
        return ("0" + parseInt(x).toString(16)).slice(-2);
    }

    c = c.match(/^rgb\((\d+),\s*(\d+),\s*(\d+)\)$/);
    return hex(c[1]) + hex(c[2]) + hex(c[3]);
}

function getForeground() {
    return rgb2hex($("body").css("color"));
}

function getBackground() {
    return rgb2hex($("body").css("background-color"));
}

function setInputVal(content) {
    $(".input").val(content);

    updateInputCols();
    //to focus on caret position
    $(".input").blur()
    focus()
}

function updateInputCols() {
    //update textarea cols
    let lines = $(".input").val().split(/\n/);
    let min = getConsoleSize()[0] - $(".prompt").text().length;
    let max = Math.max(...lines.map(l => l.length));
    $(".input").attr("cols", Math.max(min, max));
}

function focus() {

    /*
    let l = $(".input").val().length;
    $(".input")[0].selectionStart = l - 1;
    $(".input")[0].selectionEnd = l - 1;
    */

    //window.getSelection().removeAllRanges();
    if (document.activeElement != $(".input")[0]) {
        let cur = document.activeElement;
        $(".input").focus();
        if (cur != $("body")) { //focus from outside
            lineEndAction();
        }
    }
}

function getVersion() {
    Scilab({
        request: "version",
        onSuccess: (data) => {
            console.log(data);
        }
    })
}

/*shortcut*/
let shortcuts = [];
let actionBinding = {
    "console-clear": () => clearAction(),
    "console-box": () => openConsoleBox()
}

function helpBrowserAction() {
    Scilab({request: `help::${getSelectedText()}`});
}

function clearAction() {
    Scilab({request: `clear`});
}

function selectAllAction() {
    var range = document.createRange();
    range.selectNodeContents($(".output")[0]);
    window.getSelection().removeAllRanges();
    window.getSelection().addRange(range);
}

function moveInputCaret(pos) {
    let el = $(".input")[0];
    if (typeof el.selectionStart == "number") {
        el.selectionStart = el.selectionEnd = pos;
    } else if (typeof el.createTextRange != "undefined") {
        el.focus();
        let range = el.createTextRange();
        range.collapse(false);
        range.select();
    }
}

function lineBeginAction() {
    moveInputCaret(0);
}

function lineEndAction() {
    moveInputCaret($(".input").val().length);
}

function openConsoleBox() {

}

function updateLatexML() {
    let c = $(".input")[0];
    let comp = $(".formula-img");
    let idx1 = c.value.indexOf(`"$`);
    let idx2 = c.value.indexOf(`'$`);
    let idx = Math.max(idx1, idx2);

    if (idx != -1) { //latex
        start = idx + 2;
        let end = c.value.indexOf(`$`, start);
        console.log("end", c.value.indexOf(`$`, start));
        if (end == -1) {
            end = c.value.length;
        }

        console.log("bound", $(".input")[0].selectionStart, start, end);
        if (c.selectionStart >= start && c.selectionStart <= end) {
            let latex = c.value.substring(start, end);
            comp.empty();
            MathJax.texReset();
            var options = MathJax.getMetricsFor(comp[0]);
            options.display = true;

            MathJax.tex2svgPromise(latex, options).then(function (node) {
                comp.removeClass("mathml").addClass("latex");
                comp[0].appendChild(node);
                MathJax.startup.document.clear();
                MathJax.startup.document.updateDocument();

                //img position
                let width = getStringRect($(".input").val().substring(0, start)).width;
                let left = $(".input")[0].getBoundingClientRect().x + width;
                comp.css("left", left);

                $(".formula").show();
            }).catch(function (err) {
                $(".formula").hide();
            }).then(function () {
                updateScrollView();
            });
        }
    } else {
        let res = c.value.match(/"<(.*?)>.*<\/(.*)>/);
        if (res) {
            if (res.length == 3 && res[1] == res[2]) {
                let mathml = res[0].substring(1);
                comp.empty();

                MathJax.mathmlReset();
                var options = MathJax.getMetricsFor(comp[0]);
                options.display = true;

                console.log("mathml", mathml);
                MathJax.mathml2svgPromise(`<math>${mathml}</math>`, options).then(function (node) {
                    comp.removeClass("latex").addClass("mathml");
                    comp[0].appendChild(node);
                    MathJax.startup.document.clear();
                    MathJax.startup.document.updateDocument();

                    /*
                    //img position
                    let width = getStringRect($(".input").val().substring(0, start)).width;
                    let left = $(".input")[0].getBoundingClientRect().x + width;
                    comp.css("left", left);
                    */

                    $(".formula").show();
                }).catch(function (err) {
                    console.log(err);
                    $(".formula").hide();
                }).then(function () {
                    updateScrollView();
                });
            }
        }
    }

    $(".formula").hide();
}

async function updateFont(name, family, size, weight) {
    //remove current scilab-console font
    console.log("pdateFont" ,family, size, weight);
    if (scilabFont) {
        document.fonts.delete(scilabFont);
        scilabfont = null;
    }

    if (family == "Monospaced") {
        $("body").css("font-family", "monospace");
        $("body").css("font-size", size);
        $("body").css("font-weight", weight);
        return;
    }

    scilabFont = new FontFace("scilab-font", `local("${name}")`);

    try {
        await scilabFont.load();
        document.fonts.add(scilabFont);
        $("body").css("font-family", "scilab-font");
        $("body").css("font-size", size);
        $("body").css("font-weight", weight);

    } catch(e) {
        console.log(`Font ${family} failed to load`, e);
    }
}