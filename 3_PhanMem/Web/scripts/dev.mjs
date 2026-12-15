import { spawn } from "node:child_process";

const server = spawn("npm", ["--prefix", "server", "start"], { stdio: "inherit" });
const web = spawn("npm", ["--prefix", "web", "run", "dev"], { stdio: "inherit" });

function shutdown(signal) {
  server.kill(signal);
  web.kill(signal);
  process.exit(0);
}

process.on("SIGINT", () => shutdown("SIGINT"));
process.on("SIGTERM", () => shutdown("SIGTERM"));
web.on("exit", (code) => {
  server.kill("SIGTERM");
  process.exit(code ?? 0);
});
