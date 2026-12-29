if CheckGameFlag(1928) == true then
  ChangeScript("/script/sub01/sub_0032d1.lbn")
  return
elseif CheckGameFlag(1927) == false then
  ChangeScript("/script/sub01/sub_0032d2.lbn")
  return
elseif CheckGameFlag(1927) == true then
  ChangeScript("/script/sub01/sub_0032d3.lbn")
  return
end
