import { WASI, File, OpenFile, ConsoleStdout, PreopenDirectory } from "./vendor/index.js";

self.onmessage = async ({ data }) => {
  try {
    const engine = String(data.engine);
    const scenario = String(data.scenario);
    const allowed = engine === "1" ? ["monkeys", "school"] : ["monkeys", "school", "blocs", "berger"];
    if (!["1", "2"].includes(engine) || !allowed.includes(scenario)) {
      throw new Error("Choix de programme ou de problème invalide.");
    }
    const [moduleResponse, dataResponse] = await Promise.all([
      fetch(new URL("./wasm/code" + engine + ".wasm", import.meta.url)),
      fetch(new URL("./examples/" + scenario + ".txt", import.meta.url))
    ]);
    if (!moduleResponse.ok || !dataResponse.ok) throw new Error("Chargement des fichiers impossible.");
    const moduleBytes = await moduleResponse.arrayBuffer();
    const text = (await dataResponse.text()).replace(/\r\n/g, "\n");
    const encoder = new TextEncoder();
    const decoder = new TextDecoder();
    let output = "";
    const write = bytes => {
      if (output.length < 200000) output += decoder.decode(bytes, { stream: true });
    };
    const fds = [
      new OpenFile(new File([])),
      new ConsoleStdout(write),
      new ConsoleStdout(write),
      new PreopenDirectory(".", [[engine === "1" ? "monkeys.txt" : "blocs.txt", new File(encoder.encode(text))]])
    ];
    const wasi = new WASI(["moteur"], [], fds);
    const { instance } = await WebAssembly.instantiate(moduleBytes, { wasi_snapshot_preview1: wasi.wasiImport });
    const exitCode = wasi.start(instance);
    output += decoder.decode();
    self.postMessage({ type: "result", output, exitCode });
  } catch (error) {
    self.postMessage({ type: "error", message: error instanceof Error ? error.message : String(error) });
  }
};
