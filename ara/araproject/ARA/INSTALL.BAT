@echo Dosyalar C: srcnze kuruluyor...Ltfen bekleyiniz...
@c:
@md \ara
@cd \ara
@copy a:\backup\*.* 
@md \fprot
@cd \fprot
@copy a:\fprot\*.*
@cd \
@a:\patch.exe
@cd \ara
@echo Kurulum tamamlandi. 

