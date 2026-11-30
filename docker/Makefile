
# Created by Jakob Glueck 2023

# Copyright © 2023 PREVENTICUS GmbH

# Redistribution and use in source and binary forms, with or without modification,
# are permitted provided that the following conditions are met:

# 1. Redistributions of source code must retain the above copyright notice,
#    this list of conditions and the following disclaimer.

# 2. Redistributions in binary form must reproduce the above copyright notice,
#    this list of conditions and the following disclaimer in the documentation
#    and/or other materials provided with the distribution.

# 3. Neither the name of the copyright holder nor the names of its contributors
#    may be used to endorse or promote products derived from this software without
#    specific prior written permission.

# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
# ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
# WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
# DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
# ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
# (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
# LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
# ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
# SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

dpl ?= deploy.env
include $(dpl)
export $(shell sed 's/=.*//' $(dpl))

build: ## Build the container
		docker build --platform=linux/amd64 --tag $(DOCKER_NAME) .
		docker tag $(DOCKER_NAME) $(DOCKER_REPO)/$(DOCKER_NAME):$(VERSION)

run: ## Run the container interactively with the repository mounted at /workspace
		docker run --platform=linux/amd64 -it -v $(PWD)/..:/workspace $(DOCKER_NAME)

stop: ## Stop and remove a running container
		docker stop $(DOCKER_NAME) ; docker rm $(DOCKER_NAME)

push: ## Push container
		docker push  ${DOCKER_REPO}/$(DOCKER_NAME):$(VERSION)
