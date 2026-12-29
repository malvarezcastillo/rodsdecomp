if CheckGameFlag(802) == false then
  OnGameFlag(802)
elseif CheckGameFlag(803) == false then
  OnGameFlag(803)
else
  ChangeScript("/script/sub01/sub_0041h.lbn")
  return
end
