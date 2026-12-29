ChangeMapDefaultPos(2, 7, 0)
if CheckGameFlag(475) == true then
  ChangeScript("/script/sub01/sub_0036p.lbn")
  return
elseif CheckGameFlag(761) == true then
  ChangeScript("/script/sub01/sub_0036c.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0036e.lbn")
  return
end
