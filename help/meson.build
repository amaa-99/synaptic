####################
# Compile and install the HTML manual.

xmlto = find_program('xmlto')

html_install_root = pkg_datadir / 'html'

custom_target(
  'synaptic-html',
  input: 'C/synaptic.xml',
  output: 'synaptic.html',
  command: [ xmlto, 'html-nochunks', '--skip-validation', '-o', '@OUTDIR@', '@INPUT@', ],
  install: true,
  install_dir: html_install_root,
)

install_subdir(
  'C/figures',
  install_dir: html_install_root,
)
