<?php
define('TESTS_RUNNING', true);

if (! extension_loaded('template_ext')) {
    exit('template_ext extension is not loaded');
}

uses()->group('integration')->in('Integration');
