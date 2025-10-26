{
  description = "Build requirements for tofi";

  inputs.nixpkgs.url = "github:nixos/nixpkgs/nixpkgs-unstable";

  outputs = { self, nixpkgs }:
    let
      forAllSystems = f: nixpkgs.lib.genAttrs [ "x86_64-linux" ] (system:
        f { pkgs = nixpkgs.legacyPackages.${system}; this = self.packages.${system}; });
    in
    {
      packages = forAllSystems (pset: with pset; {
        default = pkgs.stdenv.mkDerivation rec {
          pname = "tofi";
          version = "0.9.1";

          src = ./.;

          depsBuildBuild = [ pkgs.pkg-config ];
          nativeBuildInputs = with pkgs; [
            meson
            ninja
            pkg-config
            scdoc
            wayland-protocols
            wayland-scanner
          ];
          buildInputs = with pkgs; [
            freetype
            harfbuzz
            cairo
            pango
            wayland
            libxkbcommon
          ];
        };
      });
    };
}
