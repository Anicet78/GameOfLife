declare module '/wasm/game.js' {
  type EmscriptenModuleFactory = (moduleArg?: Record<string, unknown>) => Promise<unknown>;

  const createModule: EmscriptenModuleFactory;

  export default createModule;
}
