project(
    'md2manc', 'c',
    version: '0.2.0',
    license: 'MIT',
    license_files: 'LICENSE',
    meson_version: '>=1.1',
    default_options: [
        'c_std=c99',
        'warning_level=3'
    ]
)

diff = find_program('diff')
md4c = dependency('md4c', version: '>=0.5')
raisetrace = dependency('raisetrace', version: '>=0.2', required: false)

add_project_arguments(
    '-D_POSIX_C_SOURCE=200809L',
    '-D_PROGRAM_VERSION="' + meson.project_version() + '"',
    '-Wvla',
    '-Wno-empty-translation-unit',
    language: 'c'
)

if raisetrace.found()
    add_project_arguments('-D_HAS_RAISETRACE', language: 'c')
endif

sources = files(
    'src/block.c',
    'src/diagnostic.c',
    'src/main.c',
    'src/span.c',
    'src/text.c'
)

entities = custom_target(
    'entities.c',
    command: ['generate_named_entities.py', '@INPUT@'],
    input: 'src/entities.json',
    output: 'entities.c',
    capture: true
)

md2manc = executable(
    'md2manc',
    sources,
    entities,
    dependencies: [md4c, raisetrace],
    install: true
)

date = run_command('date', '+%Y-%m-%d', check: true).stdout().strip()

custom_target(
    'md2manc.1',
    command: [
        md2manc,
        '-d', date,
        '-S', 'md2manc ' + meson.project_version(),
        '@INPUT@'
    ],
    input: 'docs/md2manc.1.md',
    output: 'md2manc.1',
    capture: true,
    install: true,
    install_dir: get_option('mandir') + '/man1'
)

conv_tests = [
    'basic_conv'
]

foreach conv_test : conv_tests
    test_output = custom_target(
        conv_test,
        command: [md2manc, '--no-comment', '@INPUT@'],
        input: 'tests/' + conv_test + '.md',
        output: 'test_' + conv_test + '.out',
        capture: true
    )

    test(
        conv_test + '_test',
        diff,
        args: ['-b', test_output] + files('tests/' + conv_test + '.out')
    )
endforeach

meson.add_postconf_script('compile_flags.py', 'md2manc')
