if CheckGameFlag(476) == true then
  ChangeScript("/script/sub03/sub_0079p.lbn")
  return
elseif CheckGameFlag(1604) == true then
  ChangeScript("/script/sub03/sub_0079c.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0079e.lbn")
  return
end
