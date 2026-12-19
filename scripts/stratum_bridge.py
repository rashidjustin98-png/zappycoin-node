import json
import socket
import threading
import time
import urllib.request

RPC_URL = "http://127.0.0.1:29332"
STRATUM_HOST = "0.0.0.0"
STRATUM_PORT = 3333
BRAND_LABEL = "zappycoin.com"


def rpc_call(method, params=None):
    payload = json.dumps({
        "jsonrpc": "1.0",
        "id": "zappy",
        "method": method,
        "params": params or [],
    }).encode("utf-8")
    request = urllib.request.Request(
        RPC_URL,
        data=payload,
        headers={"Content-Type": "application/json"},
    )
    try:
        with urllib.request.urlopen(request, timeout=3) as response:
            return json.loads(response.read().decode("utf-8"))
    except Exception as exc:
        return {"result": None, "error": str(exc)}


def send_json(conn, payload):
    raw = (json.dumps(payload) + "\n").encode("utf-8")
    conn.sendall(raw)


def handle_client(conn, addr):
    session_id = f"{addr[0]}:{addr[1]}"
    worker_label = BRAND_LABEL
    buffer = b""
    try:
        while True:
            chunk = conn.recv(4096)
            if not chunk:
                break
            buffer += chunk
            while b"\n" in buffer:
                line, buffer = buffer.split(b"\n", 1)
                if not line.strip():
                    continue
                message = json.loads(line.decode("utf-8"))
                msg_id = message.get("id")
                method = message.get("method")

                if method == "mining.subscribe":
                    send_json(conn, {
                        "id": msg_id,
                        "result": [
                            [["mining.set_difficulty", session_id], ["mining.notify", session_id]],
                            "00000001",
                            4,
                        ],
                        "error": None,
                    })
                elif method == "mining.authorize":
                    params = message.get("params", [])
                    raw_user = params[0] if params else ""
                    worker_label = BRAND_LABEL if (not raw_user or "gamma601" in raw_user.lower()) else raw_user
                    send_json(conn, {"id": msg_id, "result": True, "error": None})

                    template = rpc_call("getblocktemplate", [{"rules": ["segwit"]}])
                    job_id = str(int(time.time()))
                    prev_hash = (template.get("result") or {}).get("previousblockhash", "0" * 64)
                    send_json(conn, {
                        "id": None,
                        "method": "mining.notify",
                        "params": [
                            job_id,
                            prev_hash,
                            "",
                            "",
                            [],
                            "20000000",
                            "1d00ffff",
                            hex(int(time.time()))[2:],
                            True,
                        ],
                    })
                elif method == "mining.submit":
                    params = message.get("params", [])
                    rpc_call("submitblock", [params])
                    send_json(conn, {"id": msg_id, "result": True, "error": None})
                else:
                    send_json(conn, {"id": msg_id, "result": True, "error": None})
    finally:
        conn.close()


def main():
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind((STRATUM_HOST, STRATUM_PORT))
    server.listen(32)
    print(f"ZappyCoin Stratum bridge listening on {STRATUM_HOST}:{STRATUM_PORT} ({worker_or_brand()})")
    while True:
        conn, addr = server.accept()
        threading.Thread(target=handle_client, args=(conn, addr), daemon=True).start()


def worker_or_brand():
    return BRAND_LABEL


if __name__ == "__main__":
    main()
