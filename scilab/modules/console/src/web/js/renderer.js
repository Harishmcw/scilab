$(document).ready(() => {

    document.addEventListener('keyup', function(event) {
        if(event.key == "I" && event.ctrlKey && event.shiftKey) {
            Scilab({request: "devtools"});
        }
    });

    let start = Date.now();
    Scilab({
        request: "id",
        onSuccess: function(response) {
            let end = Date.now();
            window.latency = end - start;

            let id = JSON.parse(response);
            $(".GO_FIGURE").attr("id", id);
            figure_uid = id;
            setProp(figure_uid, "immediate", true);
            setProp(figure_uid, "properties", {});
            managed.add(id);
            Scilab({request: "ready"});
        }
     });

}