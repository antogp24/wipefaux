#!/bin/sh

bear --append -- make BUILD=Debug && mkpsxiso CDLAYOUT.xml -y
