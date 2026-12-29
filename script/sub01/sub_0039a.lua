if CheckGameFlag(783) == true and CheckGameFlag(784) == false then
  ChangeScript("/script/sub01/sub_0039f.lbn")
  return
elseif CheckGameFlag(782) == true and CheckGameFlag(783) == false then
  ChangeScript("/script/sub01/sub_0039e.lbn")
  return
elseif CheckGameFlag(781) == true and CheckGameFlag(782) == false then
  ChangeScript("/script/sub01/sub_0039d.lbn")
  return
elseif CheckGameFlag(780) == true and CheckGameFlag(781) == false then
  ChangeScript("/script/sub01/sub_0039c.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0039b.lbn")
  return
end
