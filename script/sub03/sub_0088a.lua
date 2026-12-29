ChangeMapDefaultPos(4, 5, 0)
if CheckGameFlag(477) == true then
  ChangeScript("/script/sub03/sub_0088p.lbn")
  return
elseif CheckGameFlag(1803) == true then
  ChangeScript("/script/sub03/sub_0088c.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0088e.lbn")
  return
end
