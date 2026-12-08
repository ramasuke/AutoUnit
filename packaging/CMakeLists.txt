# NuGet のパッケージ (AutoUnit.<version>.nupkg) を作る。nuget.exe は使わず、
# 中身を並べて zip で固める。出力のフォルダはそのままローカルの置き場になる。
set(stage ${CMAKE_CURRENT_BINARY_DIR}/stage)
set(AUTO_UNIT_NUGET_FEED ${PROJECT_BINARY_DIR}/nuget CACHE INTERNAL "")
set(nupkg ${AUTO_UNIT_NUGET_FEED}/AutoUnit.${PROJECT_VERSION}.nupkg)
set(nuget_dir ${CMAKE_CURRENT_SOURCE_DIR}/nuget)
set(AUTO_UNIT_URL https://github.com/ramasuke/AutoUnit)

# 作ったときのコミットを nuspec に残す。git の木でなければ書かない。
set(AUTO_UNIT_NUSPEC_COMMIT "")
find_package(Git QUIET)
if(Git_FOUND)
	execute_process(
		COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
		WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
		OUTPUT_VARIABLE commit
		OUTPUT_STRIP_TRAILING_WHITESPACE
		ERROR_QUIET
		RESULT_VARIABLE git_result)
	if(git_result EQUAL 0)
		set(AUTO_UNIT_NUSPEC_COMMIT " commit=\"${commit}\"")
	endif()
endif()
configure_file(${nuget_dir}/AutoUnit.nuspec.in
	${CMAKE_CURRENT_BINARY_DIR}/AutoUnit.nuspec @ONLY)

# nuget.org はリポジトリの中への相対リンクをたどれないので、その版のタグへの
# 絶対リンクに書き換える。
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
	${PROJECT_SOURCE_DIR}/README.md)
file(READ ${PROJECT_SOURCE_DIR}/README.md readme)
string(REGEX REPLACE "\\]\\(([^):#]+)\\)"
	"](${AUTO_UNIT_URL}/blob/v${PROJECT_VERSION}/\\1)" readme "${readme}")
file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/README.md CONTENT "${readme}" @ONLY)

file(GLOB_RECURSE headers CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/include/*.h)

add_custom_command(
	OUTPUT ${nupkg}
	COMMAND ${CMAKE_COMMAND} -E rm -rf ${stage}
	COMMAND ${CMAKE_COMMAND} -E make_directory
		${stage}/build/native ${stage}/_rels ${AUTO_UNIT_NUGET_FEED}
	COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/include ${stage}/include
	COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/AutoUnit.nuspec ${stage}
	COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/README.md ${stage}
	COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_SOURCE_DIR}/LICENSE ${stage}/LICENSE.txt
	COMMAND ${CMAKE_COMMAND} -E copy ${nuget_dir}/[Content_Types].xml ${stage}
	COMMAND ${CMAKE_COMMAND} -E copy ${nuget_dir}/_rels/.rels ${stage}/_rels
	COMMAND ${CMAKE_COMMAND} -E copy ${nuget_dir}/AutoUnit.targets ${stage}/build/native
	COMMAND ${CMAKE_COMMAND} -E rm -f ${nupkg}
	COMMAND ${CMAKE_COMMAND} -E chdir ${stage}
		${CMAKE_COMMAND} -E tar cf ${nupkg} --format=zip --
		AutoUnit.nuspec README.md LICENSE.txt [Content_Types].xml _rels build include
	DEPENDS
		${headers}
		${CMAKE_CURRENT_BINARY_DIR}/AutoUnit.nuspec
		${CMAKE_CURRENT_BINARY_DIR}/README.md
		${PROJECT_SOURCE_DIR}/LICENSE
		${nuget_dir}/AutoUnit.targets
		${nuget_dir}/[Content_Types].xml
		${nuget_dir}/_rels/.rels
	COMMENT "Packing AutoUnit.${PROJECT_VERSION}.nupkg"
	VERBATIM)
add_custom_target(auto_unit_nuget ALL DEPENDS ${nupkg})
