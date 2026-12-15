####################
# Compile and install the HTML manual.

xmlto = find_program('xmlto')

html_install_root = pkg_datadir / 'html'

custom_target(
  'synaptic-html',
  input: ['C/synaptic.xml', 'synaptic.xsl'],
  output: 'synaptic.html',
  command: [xmlto, 'xhtml-nochunks', '--skip-validation', '-o', '@OUTDIR@', '@INPUT0@', '-m', '@INPUT1@'],
  install: true,
  install_dir: html_install_root,
)

install_subdir('C/figures', install_dir: html_install_root)
install_data('synaptic.css', install_dir: html_install_root)
