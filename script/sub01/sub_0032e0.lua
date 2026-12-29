if CheckGameFlag(1929) == true then
  ChangeScript("/script/sub01/sub_0032e1.lbn")
  return
elseif CheckGameFlag(1928) == false then
  ChangeScript("/script/sub01/sub_0032e2.lbn")
  return
elseif CheckGameFlag(1928) == true then
  ChangeScript("/script/sub01/sub_0032e3.lbn")
  return
end
