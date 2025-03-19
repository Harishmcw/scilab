var callback = {};
function toScilab(msg, cb) {
    if (cb !== undefined) {
        Scilab({
            request: JSON.stringify(msg),
            onSuccess: (id) => {
                callback[id] = cb;
            }
        })
    } else {
        Scilab({request: JSON.stringify(msg)})
    }
}

function fromScilabInternal(msg) {
    console.log("fromScilabInternal", msg);
    msg = JSON.parse(msg);

    if (typeof msg === "object" && Object.keys(msg).includes("scilabcallbackID")) {
        let cb = callback[msg.scilabcallbackID]
        if (cb !== undefined) {
            cb(msg.data);
            delete callback[msg.scilabcallbackID];
        }
    } else {
        if (fromScilab != undefined) {
            fromScilab(msg)
        }
    }
}
