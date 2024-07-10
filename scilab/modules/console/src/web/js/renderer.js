var lastCR = true;
$(document).ready(() => {

    document.addEventListener('keyup', function(event) {
        if(event.key == "I" && event.ctrlKey && event.shiftKey) {
            Scilab({request: "devtools"});
         }
    });

    $("body").on( "contextmenu", function() {
        console.log(this);
        Scilab({request: "contextmenu"});
    });

    $(".prompt").on("focus", () => {
        $(".input").focus();
    });

    $(".output").on("focus", () => {
        $(".input").focus();
    });

    $(".input").on("focus", () => {
        console.log("focus");
        Scilab({request: "focus"});
    })

    $(".controls").on("focus", () => {
        console.log("focus");
        Scilab({request: "focus"});
    })

    Scilab({request: "ready"});

    $(".reload").click( () => {
        Scilab({request: "reload"});
    });

    $(".add").click( () => {
        if (lastCR) {
            $(".output").append($("<pre>").addClass("NoCR").text("--> toto"));
        } else {
            $(".output").append($("<pre>").addClass("NoCR").text(" toto"));
        }

        lastCR = false;
        $(".console")[0].scrollTop = $(".console")[0].scrollHeight;
    })

    $(".addCR").click( () => {
        if (lastCR) {
           $(".output").append($("<pre>").addClass("NoCR").text("--> titi"));
        } else {
            $(".output").append($("<pre>").addClass("NoCR").text(" titi"));
        }

        $(".output").append($("<pre>").addClass("withCR").text(""));
        lastCR = true;
        $(".console")[0].scrollTop = $(".console")[0].scrollHeight;
    })

    $(".remove").click( () => {
        $(".output pre").remove();
        $(".console")[0].scrollTop = $(".console")[0].scrollHeight;
    })

    $(".input").on("keypress", function( event ) {
        if ( event.which != 13 ) {
            return;
        }

        console.log("key", event.which);
        event.preventDefault();

        disableInput();
        Scilab({request: `input::${$(".input").val()}`});
        $(".input").val("");
    });

    $(".input").on("paste", function() {
        console.log($(".input").val());
    });
});

function disableInput() {
    $(".input-group").addClass("hide-input");
    $(".input").blur();
    $("body").addClass(".progress");
}

function enableInput() {
    $(".input-group").removeClass("hide-input");
    $(".input").focus();
    $("body").removeClass(".progress");
}

function fromJava(msg) {
    console.log("msg", msg);

    switch(msg.type)
    {
        case "lock-input":
            disableInput();
            break;
        case "unlock-input":
            enableInput();
            break;
        case "blur":
            console.log("blur");
            $(".input").blur();
            break;
        case "output":
            console.log("output", msg);
            $(".output").append($("<pre>").addClass("NoCR").text(msg.data1));
            if (msg.data2) {
                $(".output").append($("<pre>").addClass("withCR"));
            }

            break;
        case "bgcolor":
            console.log("bgcolor", msg.data1);
            $(".console").css("background-color", msg.data1)
            break;
        case "fgcolor":
            console.log("fgcolor", msg.data1);
            $(".console").css("color", msg.data1)
            break;
        default:
        console.log(msg);
            break;
        }
    //$(".console").append($("<pre>").text(msg.data));
    //updateSize();
}

function updateSize() {
    let c = $(".console");
    let h = c[0].scrollHeight;
    let w = c[0].scrollWidth;
    console.log("size", w, h);
    Scilab({request: `size:${w}::${h}`});
}
