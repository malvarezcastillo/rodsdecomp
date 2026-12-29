if CheckGameFlag(860) == true then
  ChangeScript("/script/sub01/sub_0044d.lbn")
  return
elseif GetGameProgress() >= 400 and CheckGameFlag(860) == false then
  ChangeScript("/script/sub01/sub_0044e.lbn")
  return
elseif CheckGameFlag(860) == false then
  ChangeScript("/script/sub01/sub_0044f.lbn")
  return
end
