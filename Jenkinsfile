pipeline {
    agent any
    options { skipDefaultCheckout(true); timeout(time: 10, unit: 'MINUTES') }
    stages {
        stage('Checkout') { steps { checkout scm } }
        stage('Build and test C') { steps { sh 'make clean check' } }
    }
}

