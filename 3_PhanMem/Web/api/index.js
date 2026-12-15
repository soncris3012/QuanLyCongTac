import { createApp } from "../server/src/app.js";
import { tryAutoConnect } from "../server/src/db.js";

const app = createApp();
let initialized = false;

export default async function handler(req, res) {
  if (!initialized) {
    initialized = true;
    await tryAutoConnect().catch(() => {});
  }
  return app(req, res);
}
