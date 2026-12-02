from http.server import BaseHTTPRequestHandler, HTTPServer
import json
import subprocess


# =========================================
# START C++ BRIDGE
# =========================================

CPP_PROGRAM = "./kc_bridge.exe"

cpp = subprocess.Popen(
    [CPP_PROGRAM],
    stdin=subprocess.PIPE,
    stdout=subprocess.PIPE,
    stderr=subprocess.PIPE,
    text=True,
    bufsize=1
)


# =========================================
# HTTP HANDLER
# =========================================

class KernelHandler(BaseHTTPRequestHandler):

    # -------------------------------------
    # SEND JSON
    # -------------------------------------

    def send_json(self, data):

        response = json.dumps(data).encode()

        self.send_response(200)
        self.send_header(
            "Content-Type",
            "application/json"
        )
        self.send_header(
            "Access-Control-Allow-Origin",
            "*"
        )
        self.send_header(
            "Content-Length",
            str(len(response))
        )

        self.end_headers()

        self.wfile.write(response)

    # -------------------------------------
    # OPTIONS
    # -------------------------------------

    def do_OPTIONS(self):

        self.send_response(200)

        self.send_header(
            "Access-Control-Allow-Origin",
            "*"
        )
        self.send_header(
            "Access-Control-Allow-Methods",
            "POST, GET, OPTIONS"
        )
        self.send_header(
            "Access-Control-Allow-Headers",
            "Content-Type"
        )

        self.end_headers()

    # -------------------------------------
    # POST
    # -------------------------------------

    def do_POST(self):

        length = int(
            self.headers.get(
                "Content-Length",
                0
            )
        )

        body = self.rfile.read(length)

        try:

            data = json.loads(body)

        except Exception:

            self.send_json({
                "success": False,
                "message": "Invalid JSON"
            })

            return

        # =================================
        # ADD PROCESS
        # =================================

        if self.path == "/process/add":

            pid = data["pid"]
            name = data["name"]
            arrival = data["arrival"]
            burst = data["burst"]
            priority = data["priority"]

            command = (
                f"ADD {pid} {name} "
                f"{arrival} {burst} {priority}\n"
            )

            cpp.stdin.write(command)
            cpp.stdin.flush()

            response = cpp.stdout.readline().strip()

            self.send_json({
                "success": response == "PROCESS_ADDED",
                "message": response
            })

            return

        # =================================
        # CPU SCHEDULING
        # =================================

        if self.path == "/cpu/run":
        
            try:
                data = json.loads(body)

                algorithm = data["algorithm"]
                processes = data["processes"]

                n = len(processes)

                command = algorithm + " " + str(n)

                if algorithm == "RR":
                    command += " " + str(data["quantum"])

                for p in processes:
                    command += " " + str(p["pid"])
                    command += " " + p["name"]
                    command += " " + str(p["arrivalTime"])
                    command += " " + str(p["burstTime"])
                    command += " " + str(p["priority"])

                print("Sending to C++:", command)

                cpp.stdin.write(command + "\n")
                cpp.stdin.flush()

                while True:
                    line = cpp.stdout.readline()

                    if not line:
                        send_json({
                            "error": "C++ bridge stopped responding"
                        }, 500)
                        return

                    line = line.strip()

                    print("C++:", line)

                    if line.startswith("RESULT "):
                        parts = line.split()

                        if len(parts) != 3:
                            send_json({
                                "error": "Invalid RESULT from C++: " + line
                            }, 500)
                            return

                        avg_wt = float(parts[1])
                        avg_tat = float(parts[2])

                        send_json({
                            "averageWaitingTime": avg_wt,
                            "averageTurnaroundTime": avg_tat
                        })

                        return

                return

            except Exception as e:
                print("CPU ERROR:", e)

                send_json({
                    "error": str(e)
                }, 500)

                return
            # -----------------------------
            # ADD PROCESS DATA
            # -----------------------------

            for process in processes:

                command += (
                    f" {process['pid']}"
                    f" {process['name']}"
                    f" {process['arrival']}"
                    f" {process['burst']}"
                    f" {process['priority']}"
                )

            command += "\n"

            # -----------------------------
            # SEND TO C++
            # -----------------------------

            cpp.stdin.write(command)
            cpp.stdin.flush()

            # -----------------------------
            # READ C++ RESULT
            # -----------------------------

            result = ""

            while True:

                line = cpp.stdout.readline().strip()

                if not line:
                    break

                if line.startswith("RESULT "):

                    result = line
                    break

            parts = result.split()

            # -----------------------------
            # VALID RESULT
            # -----------------------------

            if (
                len(parts) == 3
                and parts[0] == "RESULT"
            ):

                avg_wt = float(parts[1])
                avg_tat = float(parts[2])

                self.send_json({

                    "success": True,

                    "algorithm": algorithm,

                    "averageWaitingTime":
                        avg_wt,

                    "averageTurnaroundTime":
                        avg_tat

                })

                return

            # -----------------------------
            # INVALID C++ RESPONSE
            # -----------------------------

            self.send_json({

                "success": False,

                "message":
                    "Invalid response from C++ scheduler",

                "raw": result

            })

            return

        # =================================
        # UNKNOWN ENDPOINT
        # =================================

        self.send_json({

            "success": False,

            "message": "Unknown endpoint",

            "path": self.path

        })

    # -------------------------------------
    # DISABLE LOGGING
    # -------------------------------------

    def log_message(self, format, *args):
        return


# =========================================
# START SERVER
# =========================================

server = HTTPServer(
    ("localhost", 8000),
    KernelHandler
)

print(
    "KernelCraft HTTP Bridge running "
    "on port 8000"
)

server.serve_forever()