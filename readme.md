pour les tests de twister , on efface tous les dir twister-out* de test a chaque fois qu'on fait un nouveau test 
tandis que l initialsation est faite avec ./bashrc
twister_test() {
	source ~/projet/zep/.venv/bin/activate
	cd ~/projet/zep/app_noeud || return
	rm -rf twister-out*
	west twister -T tests -p native_sim --inline-logs
}
source ~/.bashrc