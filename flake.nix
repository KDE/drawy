# SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
#
# SPDX-License-Identifier: GPL-3.0-or-later

{
  description = "x86_64 dev environment for Drawy, the whiteboard app.";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

    systems = {
      url = "github:nix-systems/default";
    };

    git-hooks = {
      url = "github:cachix/git-hooks.nix";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs =
    {
      self,
      nixpkgs,
      systems,
      ...
    }@inputs:
    let
      forEachSystem = nixpkgs.lib.genAttrs (import systems);
    in
    {
      devShells = forEachSystem (system: {
        default =
          let
            pkgs = nixpkgs.legacyPackages.${system};
            inherit (self.checks.${system}.pre-commit-check) shellHook enabledPackages;
          in
          pkgs.mkShell {
            shellHook = ''
              ${shellHook}

              export RELEASEME_DIR="$PWD/.cache/releaseme"

              # make releaseme available
              if [ ! -d "$RELEASEME_DIR/.git" ]; then
                mkdir -p "$(dirname "$RELEASEME_DIR")"
                echo "Cloning KDE releaseme..."
                git clone https://invent.kde.org/sdk/releaseme "$RELEASEME_DIR" || {
                  echo "Error: Failed to clone KDE releaseme." >&2
                  return 1
                }
              fi

              export PATH="$RELEASEME_DIR:$PATH"
              export QT_PLUGIN_PATH="${pkgs.qt6.qtbase}/lib/qt-6/plugins:${pkgs.qt6.qtsvg}/lib/qt-6/plugins:${pkgs.kdePackages.plasma-integration}/lib/qt-6/plugins:${pkgs.kdePackages.breeze}/lib/qt-6/plugins''${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
            '';

            buildInputs =
              enabledPackages
              ++ (with pkgs; [
                # Qt
                qt6.qttools
                qt6.qtbase
                qt6.qtsvg
                qtcreator

                pre-commit
                cmake
                clazy
                ninja
                bear
                entr
                zstd.dev
                pkg-config
                reuse
                libclang.python
                kdePackages.extra-cmake-modules
                kdePackages.kcrash.dev
                kdePackages.kwidgetsaddons
                kdePackages.kconfig
                kdePackages.kconfigwidgets
                kdePackages.kxmlgui
                kdePackages.syntax-highlighting
                kdePackages.kdoctools
                kdePackages.breeze
                kdePackages.breeze-icons
                kdePackages.plasma-integration

                # for releaseme
                ruby
                gnupg
              ]);
          };
      });

      checks = forEachSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
      in
      {
        pre-commit-check = inputs.git-hooks.lib.${system}.run {
          src = ./.;

          excludes = [
            "^po/"
            "\\.desktop"
            "Messages.sh"
          ];

          hooks = {
            trim-trailing-whitespace.enable = true;
            end-of-file-fixer.enable = true;

            check-added-large-files.enable = true;
            check-case-conflicts.enable = true;
            check-symlinks.enable = true;
            check-executables-have-shebangs.enable = true;

            check-xml.enable = true;

            check-yaml = {
              enable = true;
              args = [ "--allow-multiple-documents" ];
              excludes = [ "^\\.clang-tidy" ];
            };

            check-json.enable = true;

            clang-format = {
              enable = true;
              package = pkgs.clang-tools;
              types_or = pkgs.lib.mkForce [
                "c"
                "c++"
              ];
            };
          };
        };
      });
    };
}
